#include "Move.hpp"
#include "Board.hpp"
#include "Attacks.hpp"

const AttackTable attacks = init_attacks();

Board make_move(const Board& board, const Move& move){
    REFACTOR TOMORROW!!!!!!
    //Copy the board value
    Board out_board = board;

    U8 moved_piece = move.moved_piece;
    U64 from = 1ULL << move.from;
    U64 to = 1ULL << move.to;

    Colors new_side_to_move = White;
    if (out_board.side_to_move == White) new_side_to_move = Black;

    //Update piece and color bitboard of moved piece
    out_board.pieces[moved_piece] = (out_board.pieces[moved_piece] & ~from) | to;
    out_board.colors[out_board.side_to_move] = (out_board.colors[out_board.side_to_move] & ~from) | to;

    //Castle Rights
    //Moving the king
    if (moved_piece == K){
        if (out_board.side_to_move == White){
            out_board.castle_rights &= 0b1100;
        }
        else out_board.castle_rights &= 0b0011;
    }
    //Moving or capturing the rook
    if (move.from == 7 or move.to == 7){
        out_board.castle_rights &= 0b1110;
    }
    else if (move.from == 0 or move.to ==0){
        out_board.castle_rights &= 0b1101;
    }
    if (move.from == 63 or move.to == 63){
        out_board.castle_rights &= 0b1011;
    }
    else if (move.from == 56 or move.to == 56){
        out_board.castle_rights &= 0b0111;
    }

    //En passant Logic
    if( moved_piece == P and std::abs(move.from - move.to) == 16){
        out_board.en_passant = (move.from + move.to)/2;
    }
    else out_board.en_passant = -1;
    //Half move Logic
    out_board.half_move_clock += 1;
    if (moved_piece == P) out_board.half_move_clock = 0;

    //Captured Piece Logic
    if (move.captured_piece != No_Piece) {
        out_board.half_move_clock =0;
        out_board.pieces[move.captured_piece] = out_board.pieces[move.captured_piece] & ~to;
        out_board.colors[out_board.side_to_move] = out_board.colors[out_board.side_to_move] & ~to;
    }
    //Is castle logic (note you cant castle twice)
    if (move.castle != false){
        U64 rook_from = 0;
        U64 rook_to = 0;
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
        U64 rt_64 = 1ULL << rook_to;
        U64 rf_64 = 1ULL << rook_from;
        out_board.pieces[R] = (out_board.pieces[R] & ~rf_64) | rt_64;
        out_board.colors[out_board.side_to_move] = (out_board.colors[out_board.side_to_move] & ~rf_64) | rt_64;
    }
    //Promotion Logic
    if (move.promotion != No_Piece){
        out_board.pieces[P] &= ~to;
        out_board.pieces[move.promotion] |= to;
        
    }
    if(new_side_to_move == White) out_board.full_move_number+=1;
    //Color Update
    out_board.side_to_move = new_side_to_move;
    return out_board;
}