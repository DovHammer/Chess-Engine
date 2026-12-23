#include <cstdint>
#include <string_view>
#include <cassert>
#include <iostream>
#include "../include/Helpers.hpp"

typedef uint64_t U64;

struct Board{
    //six pieces
    U64 Kings;
    U64 Queens;
    U64 Rooks;
    U64 Bishops;
    U64 Knights;
    U64 Pawns;    

    //2 colors
    U64 White;
    U64 Black;

    void set_up(){
        Kings = text_to_hex("d8") | text_to_hex("d1");
        Queens = text_to_hex("e8") | text_to_hex("e1");
        Rooks = text_to_hex("a8") | text_to_hex("a1") | text_to_hex("h8") | text_to_hex("h1");
        Bishops = text_to_hex("c8") | text_to_hex("c1") | text_to_hex("f8") | text_to_hex("f1");
        Knights = text_to_hex("b8") | text_to_hex("b1") | text_to_hex("g8") | text_to_hex("g1");
        Pawns = 0xFF00000000FF00ULL;

        White = 0xFFFF000000000000ULL;
        Black = 0x000000000000FFFFULL;
    }
};

int main(){
    Board board;
    board.set_up();

    //visualize the board. 
    std::cout << "   a b c d e f g h" << std::endl;
    for (int r = 0; r<8; ++r){
        std::cout << "R" << 8-r << " ";
        for(int f= 7; f>=0; --f){
            int RF = r*8 +f;
            U64 square = 1ULL << RF;
            if ((board.Kings & square) != 0) std::cout << "K ";
            else if ((board.Queens & square) != 0) std::cout << "Q ";
            else if ((board.Rooks & square) != 0) std::cout << "R ";
            else if ((board.Bishops & square) != 0) std::cout << "B ";
            else if ((board.Knights & square) != 0) std::cout << "N ";
            else if ((board.Pawns & square) != 0) std::cout << "P ";
            else std::cout << 0 << " ";
        }
        std::cout << std::endl;
    }
    print_bitboard(board.Bishops);
    return 0;
}