#include "simple_eval.hpp"
#include "Board.hpp"
#include "Helpers.hpp"
#include <iostream>

int main(){
    std::string_view starting_position = "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1";
    Board start_board = load_fen(starting_position);

    int eval = mini_eval(start_board);
    std::cout << "Eval: " << eval/100.0 << std::endl;
}