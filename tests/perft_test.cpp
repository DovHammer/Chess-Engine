#include "Attacks.hpp"
#include "Board.hpp"
#include "Move.hpp"
#include "MoveGen.hpp"
#include <iostream>

U64 Perft(int depth, const Board& board, const AttackTable& attack_table){
    
    U64 nodes = 0;

    if (depth == 0){
        return 1ULL;
    }

    MoveList move_list = generate_legal_moves(board, attack_table);

    if (depth == 1) return move_list.count;

    for (int i =0; i<move_list.count; ++i){
        Board new_board = make_move(board, move_list.moves[i]);
        nodes += Perft(depth-1, new_board, attack_table);
    }
    return nodes;
}


int main(){
    std::string_view starting_position = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    std::string_view Kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
    std::string_view endgame = "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1";
    std::string_view promotion_check_castle = "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1";

    Board start_board = load_fen(starting_position);
    Board kiwi_board = load_fen(Kiwipete);
    Board endgame_board = load_fen(endgame);
    Board pcc_board =  load_fen(promotion_check_castle);

    AttackTable attack_table = init_attacks();
    std::cout << "Start Board" << std::endl;
    for (int depth = 1; depth<6; ++depth){
        U64 nodes = Perft(depth,start_board,attack_table);
        std::cout<<"Depth "<< depth << ": " << nodes << std::endl;
    }
    std::cout <<std::endl;

    std::cout << "Kiwi Board" << std::endl;
    for (int depth = 1; depth<5; ++depth){
        U64 nodes = Perft(depth,kiwi_board,attack_table);
        std::cout<<"Depth "<< depth << ": " << nodes << std::endl;
    }
    std::cout << std::endl;

    std::cout << "Endgame Board" << std::endl;
    for (int depth = 1; depth<6; ++depth){
        U64 nodes = Perft(depth,endgame_board,attack_table);
        std::cout<<"Depth "<< depth << ": " << nodes << std::endl;
    }
    std::cout << std::endl;

    std::cout << "PCC Board" << std::endl;
    for (int depth = 1; depth<6; ++depth){
        U64 nodes = Perft(depth,pcc_board,attack_table);
        std::cout<<"Depth "<< depth << ": " << nodes << std::endl;
    }





}