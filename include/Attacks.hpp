#pragma once
#include <array>
#include "Types.hpp"

//A table of the different possible moves a given peice can make given a square
struct AttackTable{

    std::array<std::array<U64,64>,2> pawn_attacks = {};
    std::array<U64,64> king_attacks = {};
    std::array<U64,64> knight_attacks = {};

};

AttackTable init_attacks();