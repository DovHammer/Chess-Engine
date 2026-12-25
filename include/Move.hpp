#pragma once
#include <cassert>
#include <array>
#include <cstdint>
#include <cstddef>

#include "Types.hpp"

struct Move{
    //Basic Data
    U8 from;
    U8 to;
    U8 moved_piece;

    //Meta Data
    U8 captured_piece = No_Piece;
    U8 promotion = No_Piece;
    bool is_en_passant = false;
    bool is_castle = false;

};

//A list of different moves in a game
struct MoveList{
    std::array<Move,256> moves{};
    std::size_t count = 0;

    void push_move(const Move& m){
        assert(count < moves.size());
        moves[count++] = m;
    }
};