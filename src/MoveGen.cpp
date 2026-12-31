#include "MoveGen.hpp"
#include "Move.hpp"
#include "Types.hpp"
#include <bit>  
#include <cassert>


/*
 * The purpose of the move generator is to calculate psuedo legal moves.
 * That is, calculate the moves that are legal to make, ignoring the added complexity 
 * of moves that put the king in check. 
 * The calc_moves function will take a board and calculate if a move is psuedo-possible to make.
 * If so, it pushes that move object onto the move list. 
 * The main restrictions on piece movement is that pieces can not a) take a piece of thier own color
 * b) pass through any pieces (Besides for the knight which "jumps" i.e. does not have pass through restritions).
 * b is already implimented when calculating attacks
 * Besides for this, pawn's movement is different from thier attacking, so that is dealt here. 
 * Castling must be restricted in psuedo-legal moves as well becuase castling is restricted in
 * passing **through** squares, not just on opening up king attacks.
*/


//Helper function
U64 get_move_board(Pieces piece, int square, Colors color, const AttackTable& attack_table, U64 piece_occ){
    if(piece == P){
        return attack_table.pawn_attacks[color][square];
    }
    if (piece == K ){
        return attack_table.king_attacks[square];
    }
    if(piece == Q){
        return get_queen_attacks(square, piece_occ);
    }
    if(piece == R){
        return get_rook_attacks(square, piece_occ);
    }
    if(piece == N){
        return attack_table.knight_attacks[square];
    }
    if(piece == B){
        return get_bishop_attacks(square, piece_occ);
    }
    return 0;

}

MoveList calc_moves(const Board& board, const AttackTable& attack_table){
    MoveList out;
    constexpr std::array<Pieces,6> chess_pieces = {K,Q,R,N,B,P};
    constexpr std::array<Pieces,4> promotable_pieces = {Q,R,N,B};

    Colors atk_color = board.side_to_move;
    Colors dfn_color;
    atk_color == White ? dfn_color = Black : dfn_color = White;

    U64 piece_occ = board.colors[White] | board.colors[Black];
    

    for (Pieces piece : chess_pieces){

        U64 piece_bits = board.pieces[piece] & board.colors[atk_color];
        //Loop through each piece
        while(piece_bits != 0){
            int square = std::countr_zero(piece_bits); 
            U64 move_board = get_move_board(piece, square, atk_color,  attack_table, piece_occ);


            Move castle_move{};
            castle_move.moved_piece = piece;
            castle_move.from = square;

            //Pawn Moves
            if (piece == P){
                //Remove non-attacking diagonal moves
                move_board &= (board.colors[dfn_color]);
                    
                int rank = square /8;
                if (atk_color == White ){
                    //Add pushing moves
                    int one_push = square+8;
                    if(piece_at_square(board,one_push) == No_Piece){
                        move_board |= (1ULL << one_push);
                        //Double Jumps
                        if (rank == 1 and piece_at_square(board,one_push+8) == No_Piece){
                            move_board |= (1ULL << (one_push + 8));
                        }
                    }
                }
                else{
                    //Add pushing moves
                    int one_push = square-8;
                    if (piece_at_square(board,one_push) == No_Piece){
                        move_board |= (1ULL << one_push);
                        //Double Jumps
                        if (rank == 6 and piece_at_square(board,one_push-8) == No_Piece){
                            move_board |= (1ULL << (one_push - 8));
                        }
                    }
                }
                //En passant
                if (board.en_passant != -1){
                    if((attack_table.pawn_attacks[atk_color][square] & (1ULL<<board.en_passant)) != 0){
                        move_board |= (1ULL << board.en_passant);
                    }
                }
            }
            //Castling Logic
            if (piece == K){
                if(atk_color == White and is_square_attacked(4,board,dfn_color, attack_table) == false){
                    //Check you have castling rights, the landing square is empty, the path is empty, the square is not attacked, and the king is not in check. 
                    if((board.castle_rights & 0b0001)!= 0 and (((1ULL << 6)|(1ULL << 5)) & piece_occ) == 0 and is_square_attacked(5, board, dfn_color,attack_table) == false){
                        castle_move.castle = true;
                        castle_move.to = 6;
                        out.push_move(castle_move);
                    }
                    if((board.castle_rights & 0b0010)!= 0 and (((1ULL << 3)|(1ULL << 2)|(1ULL << 1)) & piece_occ) == 0 and is_square_attacked(3,board,dfn_color,attack_table) == false){
                        castle_move.castle = true;
                        castle_move.to = 2;
                        out.push_move(castle_move);
                    }
                }
                if(atk_color == Black and is_square_attacked(60,board,dfn_color,attack_table) == false){
                    if((board.castle_rights& 0b0100) != 0 and (((1ULL << 61)|(1ULL << 62)) & piece_occ) == 0 and is_square_attacked(61,board,dfn_color,attack_table) == false){
                        castle_move.castle = true;
                        castle_move.to = 62;
                        out.push_move(castle_move);
                    }
                    if((board.castle_rights & 0b1000) != 0 and (((1ULL << 59)|(1ULL << 58)|(1ULL << 57)) & piece_occ) == 0 and is_square_attacked(59,board,dfn_color,attack_table) == false){
                        castle_move.castle = true;
                        castle_move.to = 58;
                        out.push_move(castle_move);
                    }
                }
            }

            move_board &= ~(board.colors[atk_color]); //Remove attacks on own piece
            //Loop through each attack
            while(move_board!= 0){
                Move new_move{};
                new_move.moved_piece = piece;
                new_move.from = square;

                int to = std::countr_zero(move_board);
                new_move.to = to;

                //Capture Logic
                if ((board.colors[dfn_color] & (1ULL<<to)) != 0){
                    //Check which piece
                    U8 captured_piece = piece_at_square(board,to);
                    new_move.captured_piece = captured_piece;
                }
                //Special Pawn moves
                if (piece == P){
                    //En Passant
                    if(to == board.en_passant){
                       new_move.captured_piece = P;
                       new_move.is_en_passant = true;
                    }
                    //Promotion
                    int rank = to/8;
                    if (atk_color == White and rank == 7){
                        for(Pieces promoted_piece : promotable_pieces){
                            new_move.promotion = promoted_piece;
                            out.push_move(new_move);
                        }
                        move_board &= ~(1ULL << to);
                        continue;
                    }
                    if (atk_color == Black and rank == 0){
                        for(Pieces promoted_piece : promotable_pieces){
                            new_move.promotion = promoted_piece;
                            out.push_move(new_move);
                        }
                        move_board &= ~(1ULL << to);
                        continue;
                    }
                }
                out.push_move(new_move);
                //Remove square
                move_board &= ~(1ULL << to);
            }
            piece_bits &= ~(1ULL << square);
        }
    }
    return out;
}

MoveList generate_legal_moves(const Board& board, const AttackTable& attack_table){
    MoveList out = {};
    MoveList psuedo_legal = calc_moves(board, attack_table);

    //Preform the move and check if there's a check. If so, discard.
    for (std::size_t i = 0; i<psuedo_legal.count; ++i){
        Board move_result = make_move(board, psuedo_legal.moves[i]);
        int square = std::countr_zero(move_result.pieces[K] & move_result.colors[board.side_to_move]);
        if(is_square_attacked(square, move_result,move_result.side_to_move,attack_table) == false){
                out.push_move(psuedo_legal.moves[i]); 
        }
    }
    return out;
}