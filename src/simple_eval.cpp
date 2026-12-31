#include "simple_eval.hpp"
#include "Board.hpp"
#include "Types.hpp"
#include <cstdint>
#include <bit>

/* The basic mechanism for evaluation will be material. We use centipawn metric (100 centipawn = 1 pawn).
 * The tables are from https://chessprogramming.org/Simplified_Evaluation_Function.
 * Piece-Square tables are also used. These incetivize ceartin placement of pieces (center is better than rim).
*/



int mini_eval(const Board& board){

    int eval = 0;
    int phase = 0;
    int bonus = 0;

    int square = 0;

    Colors player_side = board.side_to_move;
    Colors op_side;
    player_side == White ? op_side = Black : op_side = White;   

    //Start from end to allow for phase to be calculated
    for(int piece = pieceCount -1; piece>=0; --piece){
        U64 player_board = (board.pieces[piece] & board.colors[player_side]);
        U64 op_board = (board.pieces[piece] & board.colors[op_side]);

        //Add material of the player and subtract material of the opponent
        int num_player_pieces = std::popcount(player_board);
        int num_op_pieces = std::popcount(op_board);
        eval += (num_player_pieces * piece_values[piece]);
        eval -= (num_op_pieces * piece_values[piece]);

        //Phase Update for king calculations
        if(piece!=P){
            phase += (num_player_pieces * piece_values[piece]);
            phase += (num_op_pieces * piece_values[piece]);
        }
        //Endgame criterion -> two rooks two minor pieces two kings
        int endgame_criterion = 2*piece_values[R] + 2*piece_values[K] + 2*piece_values[B];

        //Bonuses for piece positioning
        //Note the lookup tables are from visual pov. A cute trick is to use sq Xor 56 to get proper square. as 56 = 111000
        while (player_board != 0){
            square = std::countr_zero(player_board);
            if (player_side == White){
                square = square ^ 56;
            }  
            if (phase <= endgame_criterion and piece==K){
                bonus = king_bonuses_end_game[square];
            }
            else{
                bonus = bonus_table[piece][square];
            }
            eval += bonus;
            player_board &= player_board -1;
        }
        while (op_board != 0){
            square = std::countr_zero(op_board);
            if (op_side == White){
                square = square ^ 56;
            }  
            if (phase <= endgame_criterion and piece == K){
                bonus = king_bonuses_end_game[square];
            }
            else{
                bonus = bonus_table[piece][square];
            }
            eval -= bonus;
            op_board &= op_board -1;
        }

    }

    return eval;
}