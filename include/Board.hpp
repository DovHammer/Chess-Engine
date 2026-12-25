#pragma once

#include <cstdint>
#include <array>
#include <string>
#include <cassert>
#include <string_view>
#include "Types.hpp"

U64 text_to_hex(std::string_view position);

struct Board{
    //Pieces and Colors arrays
    std::array<U64, pieceCount> pieces{};
    std::array<U64, colorCount> colors{};

    Colors side_to_move = White;  

    //Rule States
    std::uint8_t castle_rights = 0b1111; //first two bits white k/q next to black k/q
    int en_passant = -1; //Marks target square. -1 for none. 
    int half_move_clock = 0; 

    //For FEN accuracy
    int full_move_number = 1;

    void set_up(){
        pieces[K] = text_to_hex("e8") | text_to_hex("e1");
        pieces[Q] = text_to_hex("d8") | text_to_hex("d1");
        pieces[R] = text_to_hex("a8") | text_to_hex("a1") | text_to_hex("h8") | text_to_hex("h1");
        pieces[N] = text_to_hex("b8") | text_to_hex("b1") | text_to_hex("g8") | text_to_hex("g1");
        pieces[B] = text_to_hex("c8") | text_to_hex("c1") | text_to_hex("f8") | text_to_hex("f1");
        pieces[P] = 0xFF00000000FF00ULL;

        colors[White] = 0x000000000000FFFFULL;
        colors[Black] = 0xFFFF000000000000ULL;

        //Default values
        side_to_move = White;
        castle_rights = 0b1111;
        en_passant = -1;
        half_move_clock = 0;
        full_move_number = 1;
    }
};
//Convert Position as text to Position as Bitboard
U64 text_to_hex(std::string_view position);
//Convert between FEN and Board object
Board load_fen(std::string_view fen); 
std::string to_fen(const Board& board);
//Checks if a piece is at a square
U8 piece_at_square(const Board& board, int square);
