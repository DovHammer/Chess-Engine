#pragma once
#include <array>
#include "Types.hpp"
#include "Board.hpp"

//A table of the different possible moves a given peice can make given a square
struct AttackTable{
    std::array<std::array<U64,64>,2> pawn_attacks = {};
    std::array<U64,64> king_attacks = {};
    std::array<U64,64> knight_attacks = {};
};

AttackTable init_attacks();

//Sliding attacks depend on the state of the game (cant go through players
U64 get_rook_attacks(int square, U64 piece_occ);
U64 get_bishop_attacks(int square, U64 piece_occ);
U64 get_queen_attacks(int square, U64 piece_occ);

bool is_square_attacked(int square, const Board& board, Colors color, const AttackTable& attack_table);
