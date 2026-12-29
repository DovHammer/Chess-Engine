#pragma once
#include <cassert>
#include <array>
#include <cstdint>
#include <cstddef>

#include "Types.hpp"
#include "Board.hpp"

struct Move{
    //Basic Data
    U8 from;
    U8 to;
    U8 moved_piece;

    //Meta Data
    U8 captured_piece = No_Piece;
    U8 promotion = No_Piece;
    bool is_en_passant = false;
    bool castle = false;
};

inline int move_value(const Move& m){
        int out = m.captured_piece == No_Piece ? 0 : 10 * piece_values[m.captured_piece] - piece_values[m.moved_piece];
        if (m.moved_piece == K and m.captured_piece != No_Piece) out += 20000;
        if (m.promotion == Q) out += 1000; 
        return out;
}

//A list of different moves that can be made
struct MoveList{
    std::array<Move,256> moves{};
    std::size_t count = 0;

    void push_move(const Move& m){
        assert(count < moves.size());
        moves[count++] = m;
    }
};

Board make_move(const Board& board, const Move& move);