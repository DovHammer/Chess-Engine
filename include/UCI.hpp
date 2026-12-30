#pragma once
#include "Board.hpp"
#include "Move.hpp"
#include "Attacks.hpp"
#include <string>
#include <sstream>


std::string move_to_uci(const Move& m);
void parse_position(std::istringstream& iss, Board& board, const AttackTable& table);
Move parse_move(const std::string& move_string);
std::string move_to_uci(const Move& m);
void parse_go(std::istringstream& iss, const Board& board, const AttackTable& table);
void uci_loop(const AttackTable& table);