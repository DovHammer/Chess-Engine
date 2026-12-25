#include "Move.hpp"
#include "Board.hpp"
#include <cstdlib>

Board make_move(const Board& board, const Move& move){
    //Copy the board value
    Board new_board = board;
    
    //Some move fields
    U8 moved_piece = move.moved_piece;
    U64 from = 1ULL << move.from;
    U64 to = 1ULL << move.to;
    U8 captured_piece = move.captured_piece;

    //Half move Logic
    new_board.half_move_clock += 1;
    if (moved_piece == P) new_board.half_move_clock = 0;

    //Determine Who is attacking who is defending
    Colors attack_side = White;
    Colors defend_side = Black;
    if (new_board.side_to_move == Black){
        attack_side= Black;
        defend_side  = White;
    } 

    //Captured Piece Logic
    if (move.is_en_passant == true){
        new_board.half_move_clock = 0;
        
        int captured_pawn_location = 0;
        if (attack_side == White){
            captured_pawn_location = move.to - 8;
        }
        else {
            captured_pawn_location = move.to + 8;
        }
        //Remove the captured pawn
        new_board.pieces[P] = new_board.pieces[P] & ~(1ULL << captured_pawn_location);
        new_board.colors[defend_side] = new_board.colors[defend_side] & ~(1ULL << captured_pawn_location);
    }
    //Captured Piece Logic
    if (move.captured_piece != No_Piece) {
        new_board.half_move_clock = 0;
        //Remove the captured piece from pieces and from the defending color
        new_board.pieces[captured_piece] = new_board.pieces[captured_piece] & ~to;
        new_board.colors[defend_side] = new_board.colors[defend_side] & ~to;
    }

    //Update piece and color bitboard of moved piece
    new_board.pieces[moved_piece] = (new_board.pieces[moved_piece] & ~from) | to;
    new_board.colors[attack_side] = (new_board.colors[attack_side] & ~from) | to;

    //Castle Rights
    //Moving the king
    if (moved_piece == K){
        if (attack_side == White){
            new_board.castle_rights &= 0b1100;
        }
        else new_board.castle_rights &= 0b0011;
    }
    //Moving or capturing the rook('s square)
    if (move.from == 7 or move.to == 7){
        new_board.castle_rights &= 0b1110;
    }
    if (move.from == 0 or move.to ==0){
        new_board.castle_rights &= 0b1101;
    }
    if (move.from == 63 or move.to == 63){
        new_board.castle_rights &= 0b1011;
    }
    if (move.from == 56 or move.to == 56){
        new_board.castle_rights &= 0b0111;
    }

    //En passant square Logic
    if( moved_piece == P and std::abs(move.from - move.to) == 16){
        new_board.en_passant = (move.from + move.to)/2;
    }
    else new_board.en_passant = -1;

    //Castling logic (note you cant castle twice)
    if (move.castle == true){
        int rook_from = 0;
        int rook_to = 0;
        //White castling, King side Queen side; Black Caslting, King Side Queen side
        if(move.to == 6){
            rook_from = 7;
            rook_to = 5;
        }
        if(move.to == 2){
            rook_from = 0;
            rook_to = 3;
        }
        if(move.to == 62){
            rook_from = 63;
            rook_to = 61;
        }
        if(move.to == 58){
            rook_from = 56;
            rook_to = 59;
        }
        U64 rookto_64 = 1ULL << rook_to;
        U64 rookfrom_64 = 1ULL << rook_from;
        //Move the rook (King has already moved)
        new_board.pieces[R] = (new_board.pieces[R] & ~rookfrom_64) | rookto_64;
        new_board.colors[attack_side] = (new_board.colors[attack_side] & ~rookfrom_64) | rookto_64;
    }
    //Promotion Logic
    if (move.promotion != No_Piece){
        //Remove the pawn and replace it with the promoted piece
        new_board.pieces[P] &= ~to;
        new_board.pieces[move.promotion] |= to;
        
    }
    if(defend_side == White) new_board.full_move_number+=1;
    //Color Update
    new_board.side_to_move = defend_side;
    return new_board;
}