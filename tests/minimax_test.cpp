#include "Minimax.hpp"
#include "Helpers.hpp"
#include "Attacks.hpp"
#include <iostream>

int main(){

    AttackTable attack_table = init_attacks();

    std::string_view hanging_queen = "6k1/8/8/3q4/4Q3/8/8/4K3 w - - 0 1";
    std::string_view mate_in_one = "6k1/5ppp/8/8/8/8/8/4R1K1 w - - 0 1";
    std::string_view mate_in_two = "6k1/8/5K2/8/8/8/8/4Q3 w - - 0 1";

    Board hq = load_fen(hanging_queen);
    Board m1 = load_fen(mate_in_one);
    Board m2 = load_fen(mate_in_two);

    Move hq_move = find_best_move(hq, 2, attack_table);
    Move m1_move = find_best_move(m1, 2, attack_table);
    Move m2_move = find_best_move(m2, 4, attack_table);

    std::cout << "Hanging queen move: " << static_cast<int>(hq_move.to) << std::endl;
    std::cout << "Mate in one: " << static_cast<int>(m1_move.to) << std::endl;
    std::cout << "Mate in two: " << static_cast<int>(m2_move.to) << std::endl; 

    std::string_view q_test = "6k1/4p3/3p4/8/3Q4/8/8/4K3 w - - 0 1";
    Board q_board = load_fen(q_test);
    Move q_move = find_best_move(q_board, 1, attack_table);
    std::cout << "Q_test: " << static_cast<int>(q_move.to) << std::endl;

    //Check for mate at depth zero
    std::string_view mate = "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1";
    std::string_view stale = "7k/5K2/6Q1/8/8/8/8/8 b - - 0 1";

    Board mb = load_fen(mate);
    Board sb = load_fen(stale);

    int mb1 = mini_max(mb, 0,0,attack_table,-INF,INF);
    if (mb1 != -MATE) {
        std::cout << "mate at depth zero overlooked" << std::endl;
        return 1;
    }
    int sb1 = mini_max(sb,0,0,attack_table,-INF,INF);
    if (sb1 != 0){
        std::cout << "stalemate at dpeth zero misevluated" << std::endl;
        return 1;
    }





}