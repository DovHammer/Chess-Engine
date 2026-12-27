#pragma once
#include "Board.hpp"
#include "Attacks.hpp"
#include "Move.hpp"

MoveList calc_moves(const Board& board, const AttackTable& attacks_table);
U64 get_move_board(Pieces piece, int square, Colors color, const AttackTable& attack_table, U64 piece_occ);
MoveList generate_legal_moves(const Board& board, const AttackTable& attack_table);