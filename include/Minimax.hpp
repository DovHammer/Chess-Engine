#pragma once
#include "Attacks.hpp"
#include "simple_eval.hpp"
#include "Types.hpp"
#include "Board.hpp"
#include "Move.hpp"
#include "MoveGen.hpp"

int mini_max(const Board& board, int depth, int plies, const AttackTable& attack_table, int alpha, int beta);
Move find_best_move(const Board& board, int depth, const AttackTable& table);
int q_search(const Board& board,int alpha, int beta, MoveList& captures, const AttackTable& attack_table);
void victim_attacker_sort(MoveList& moves);