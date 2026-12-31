#include "UCI.hpp"
#include "Board.hpp"
#include "Attacks.hpp"
#include "MoveGen.hpp"
#include "Minimax.hpp"
#include <iostream>
#include <sstream>
#include <string>

Move parse_move(const std::string& move_string){
    // every move string is 4 char or 5 for promotion. e.g. e2e4 mean moved from e2 to e4
    Move out = {};
    out.from = (move_string[1] - '1')*8 + (move_string[0] - 'a');
    out.to = (move_string[3] - '1') *8 + (move_string[2]-'a');

    if(move_string.size() == 5){
        if(move_string[4] == 'q') out.promotion = Q;
        if(move_string[4] == 'r') out.promotion = R;
        if(move_string[4] == 'b') out.promotion = B;
        if(move_string[4] == 'n') out.promotion = N;
    }
    else out.promotion = No_Piece;
    return out;
}

std::string move_to_uci(const Move& m){
    std::string out={};
    int rank = m.from /8;
    int file = m.from %8;
    out += ('a'+file);
    out += ('1' + rank);
    rank = m.to /8; file = m.to%8;
    out += ('a'+file);
    out += ('1'+rank);
    if(m.promotion != No_Piece){
        switch(m.promotion){
            case Q : out += 'q'; break;
            case B : out += 'b'; break;
            case N : out += 'n'; break;
            case R : out += 'r'; break;
            default : break;
        }
    }
    return out;
}

void parse_position(std::istringstream& iss, Board& board, const AttackTable& table){
    std::string token;
    iss >>token;
    
    if (token == "startpos"){
        board.set_up();
        iss >> token;
    }
    else if (token == "fen"){
        std::string fen = {};
        std::string part;
        iss >> part;
        fen += part;
        while (iss >> part and part!= "moves"){
            fen += " ";
            fen += part;
        }
        board = load_fen(fen);
        token = part;
    }
    if (token == "moves"){
        std::string move_str;
        while (iss>>move_str){
            if (move_str.size() <4) continue;

            Move move = parse_move(move_str);
            //check against the possible moves to find the move
            MoveList move_list = generate_legal_moves(board, table);
            for (std::size_t i = 0; i<move_list.count; ++i){
                if (move_list.moves[i].to == move.to and move_list.moves[i].from == move.from and move_list.moves[i].promotion == move.promotion){
                    move = move_list.moves[i];
                    board = make_move(board,move);
                    break;
                }
            }
        }
    }
    return;
}

void parse_go(std::istringstream& iss, const Board& board, const AttackTable& table){
    std::string token;
    Move move = {};
    int depth = 5;
    while (iss >> token){
        if (token == "depth"){
            iss >> depth;
        }
    }
    move = find_best_move(board, depth, table);
    std::string best_uci = move_to_uci(move);
    std::cout << "info depth " << depth << " score cp 0 pv " << best_uci << '\n';
    std::cout << "bestmove " <<  best_uci << '\n' << std::flush;
}

void uci_loop(const AttackTable& table){

    Board board ={};
    board.set_up();

    std::string line;

    while(std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string token;
        iss >> token;

        if(token.empty()) continue;

        //First line
        if(token == "uci"){
            std::cout << "id name BaseEngine\n";
            std::cout << "id author DHammer\n";
            std::cout << "uciok\n" << std::flush;
        }
        else if (token == "isready") {
            std::cout << "readyok\n" << std::flush;
        }
        else if (token == "ucinewgame"){
            //reset game
            board.set_up();
        }
        else if(token == "position"){
            parse_position(iss, board, table);
        }
        else if (token == "go"){
            parse_go(iss, board, table); // output "bestmove <move>\n"
        }
        else if (token == "quit"){
            break;
        }
    }
}