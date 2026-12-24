#include <iostream>
#include "Helpers.hpp"
#include "Board.hpp"

inline constexpr std::string_view blue  = "\033[1;96m";
inline constexpr std::string_view yellow = "\033[1;93m";
inline constexpr std::string_view plain_ink = "\033[0m";



/* We will use LERF
 * a1->bit 0; b1->bit 1; a2->bit 8;
 * Therefore, bit rf = r*8 +f where r is rank, f is file
*/

//Prints out a BitBoard to terminal. Visualization tool.
void print_bitboard(U64 board)
{
    std::cout << "   a b c d e f g h\n";
    for (int r = 7; r>=0; --r){
        std::cout << "R" << r + 1 << " ";

        for(int f = 0; f<8; ++f){
            int RF = r*8 +f;

            U64 square = 1ULL << RF;

            if ((square & board) != 0) std::cout << 1 << " ";
            else std::cout << 0 << " ";
        }
        std::cout << "\n";
    }
}

//Prints out a board to terminal
void print_Board(const Board& board)
{
    //visualize the board. 
    std::cout << "   a b c d e f g h \n";
    for (int r = 7; r>=0; --r){
        std::cout << "R" << r+1 << " ";
        for(int f= 0; f<8; ++f){
            std::string ink_color = "";
            
            int RF = r*8 +f;
            U64 square = 1ULL << RF;
            
            //Styling logic
            if ((board.colors[Black] & square) != 0 ) ink_color = blue;
            else ink_color = yellow;


            if ((board.pieces[K] & square) != 0) std::cout  <<ink_color << "K " << plain_ink;
            else if ((board.pieces[Q] & square) != 0) std::cout << ink_color << "Q " << plain_ink;
            else if ((board.pieces[R] & square) != 0) std::cout << ink_color << "R " << plain_ink ;
            else if ((board.pieces[B] & square) != 0) std::cout <<  ink_color << "B " << plain_ink;
            else if ((board.pieces[N] & square) != 0) std::cout << ink_color << "N " << plain_ink;
            else if ((board.pieces[P] & square) != 0) std::cout << ink_color << "P " << plain_ink;
            else std::cout << 0 << " ";
        }
        std::cout << "\n";
    }
}