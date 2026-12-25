#pragma once

#include <cstdint>
#include <cassert>

using U64 = std::uint64_t;
using U8 = std::uint8_t;

enum Pieces{
    K,
    Q,
    R,
    B,
    N,
    P, 
    pieceCount     
};


enum Colors{
    White,
    Black,
    colorCount
};

inline constexpr U8 No_Piece = pieceCount;