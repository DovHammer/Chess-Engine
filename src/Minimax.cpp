#include "Minimax.hpp"
#include "Types.hpp"
#include <bit>
#include <algorithm>


/* The basic principle of the minimax is that the evluation of a position is perfectly symetric.
 * That is, however good my poistion is, is exactly how bad you position is.
 * Therefore, the value of my position is exactly negative the value of your position after you make the best move.
 * Therefore, we design the algorithm to evaluate a position based around a recursive call, evaluating position succesivly on the negative of the result.
*/


//Searches captures only to ensure the search does not stop too early and miss a response
//The q search goes through evry capture chain until there are only quiet moves
int q_search(const Board& board,int alpha, int beta, MoveList& captures, const AttackTable& attack_table){
    int static_eval = mini_eval(board);

    //Stand Pat
    int best_val = static_eval;
    if (best_val>= beta){
        return best_val;
    }
    if(best_val > alpha){
        alpha = best_val;
    } 

    victim_attacker_sort(captures);
    for (std::size_t i = 0; i<captures.count; ++i){
        if(captures.moves[i].captured_piece != No_Piece or captures.moves[i].promotion == Q){
            Board new_board = make_move(board, captures.moves[i]);
            MoveList next_captures = generate_legal_moves(new_board, attack_table);
            int score = -q_search(new_board, -beta,-alpha, next_captures, attack_table);

            if(score>=beta){
                return score;
            }
            if(score > best_val){
                best_val = score;
            }
            if (score > alpha){
                alpha = score;
            }
        }
    }
    return best_val;
}

//helper function
void victim_attacker_sort(MoveList& moves){
    std::sort(moves.moves.begin(), moves.moves.begin() + moves.count, [](const Move &a, const Move &b){
        return move_value(a) > move_value(b);
    });
}

//Alpha - garunteed score of the player (lower bound) Beta - Best score the player can get (assuming equal opponent)
int mini_max(const Board& board, int depth, int plies, const AttackTable& attack_table, int alpha, int beta){

    //Checkmate/Stalemate
    if(board.half_move_clock >= 100){
        return 0;
    }    

    MoveList moves_list = generate_legal_moves(board, attack_table);
    
    if (moves_list.count == 0){
        int square = std::countr_zero(board.pieces[K]&board.colors[board.side_to_move]);
        Colors opp_color = (board.side_to_move == White ? Black: White);
        
        //Checkmate
        if (is_square_attacked(square, board, opp_color, attack_table)){
            return (-MATE + plies); //Bias for faster mates
        }
        return 0; //stalemate
    }

    //Base Case
    if (depth == 0){
        return q_search(board,alpha,beta,moves_list,attack_table);
    }


    victim_attacker_sort(moves_list); //Sorts list in first guess for best move order

    for (std::size_t i = 0; i<moves_list.count; ++i){
        Board next_board = make_move(board,moves_list.moves[i]);
        
        int score = -mini_max(next_board,depth -1, plies+1, attack_table, -beta,-alpha);

        //If opponents responce is worse for him than our upper bound he will not do it
        if (score >= beta){
            return beta; 
        }

        //Update lower bound
        if(score > alpha){
            alpha = score;
        }
    }
    return alpha;   
}


//The root of the Minimax. Keeps track of the scores and moves of each move
Move find_best_move(const Board& board, int depth, const AttackTable& attack_table){
    Move out = {};
    int plies = 1;
    MoveList moves_list = generate_legal_moves(board,attack_table);
    victim_attacker_sort(moves_list); 
    int max = -INF;

    //First branch, keep track of move rankings
    for (std::size_t i = 0; i<moves_list.count; ++i){
        Board next_board = make_move(board,moves_list.moves[i]);
        int score = -mini_max(next_board,depth-1,plies, attack_table, -INF,-max);
        if(score>max){
            max = score;
            out =  moves_list.moves[i];
        }
    }
    return out;
}

