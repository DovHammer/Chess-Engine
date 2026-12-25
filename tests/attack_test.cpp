#include "Attacks.hpp"
#include "Helpers.hpp"
#include "Board.hpp"
#include "Types.hpp"
#include <cassert>
#include <bit>
#include <iostream>

namespace {
int popcount(U64 value)
{
    return __builtin_popcountll(value);
}
}

int main()
{
    AttackTable attack_table = init_attacks();

    constexpr int square_to_test = 25;
    print_bitboard(attack_table.king_attacks[square_to_test]);
    print_bitboard(attack_table.pawn_attacks[Black][square_to_test]);

    std::string_view Kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
    Board board = load_fen(Kiwipete);
    print_Board(board);
    const U64 piece_occ = board.colors[White] | board.colors[Black];
    print_bitboard(get_bishop_attacks(12,piece_occ));
    print_bitboard(get_rook_attacks(0,piece_occ));
    print_bitboard(get_bishop_attacks(40,piece_occ));
    if (!is_square_attacked(45, board, White, attack_table)) {
        std::cout << "Kiwipete White attack test failed\n";
        return 1;
    }

    constexpr U64 empty_board = 0;

    // Symmetry checks 
    for (int square_i = 0; square_i < 64; ++square_i) {
        const U64 square_i_bit = (1ULL << square_i);

        for (int square_j = 0; square_j < 64; ++square_j) {
            const U64 square_j_bit = (1ULL << square_j);

            const bool king_i_attacks_j =
                (attack_table.king_attacks[square_i] & square_j_bit) != 0;
            const bool king_j_attacks_i =
                (attack_table.king_attacks[square_j] & square_i_bit) != 0;
            if (king_i_attacks_j != king_j_attacks_i) {
                std::cout << "King symmetry failed between "
                          << square_i << " and " << square_j << "\n";
                return 1;
            }

            const bool knight_i_attacks_j =
                (attack_table.knight_attacks[square_i] & square_j_bit) != 0;
            const bool knight_j_attacks_i =
                (attack_table.knight_attacks[square_j] & square_i_bit) != 0;
            if (knight_i_attacks_j != knight_j_attacks_i) {
                std::cout << "Knight symmetry failed between "
                          << square_i << " and " << square_j << "\n";
                return 1;
            }

            // Pawns move in opposite directions, so compare White-to-Black
            // by reversing the square pair.
            const bool white_i_attacks_j =
                (attack_table.pawn_attacks[White][square_i] & square_j_bit) != 0;
            const bool black_j_attacks_i =
                (attack_table.pawn_attacks[Black][square_j] & square_i_bit) != 0;
            if (white_i_attacks_j != black_j_attacks_i) {
                std::cout << "Pawn symmetry failed between "
                          << square_i << " and " << square_j << "\n";
                return 1;
            }

            const bool rook_i_attacks_j =
                (get_rook_attacks(square_i, empty_board) & square_j_bit) != 0;
            const bool rook_j_attacks_i =
                (get_rook_attacks(square_j, empty_board) & square_i_bit) != 0;
            if (rook_i_attacks_j != rook_j_attacks_i) {
                std::cout << "Rook symmetry failed between "
                          << square_i << " and " << square_j << "\n";
                return 1;
            }

            const bool bishop_i_attacks_j =
                (get_bishop_attacks(square_i, empty_board) & square_j_bit) != 0;
            const bool bishop_j_attacks_i =
                (get_bishop_attacks(square_j, empty_board) & square_i_bit) != 0;
            if (bishop_i_attacks_j != bishop_j_attacks_i) {
                std::cout << "Bishop symmetry failed between "
                          << square_i << " and " << square_j << "\n";
                return 1;
            }

            const bool queen_i_attacks_j =
                (get_queen_attacks(square_i, empty_board) & square_j_bit) != 0;
            const bool queen_j_attacks_i =
                (get_queen_attacks(square_j, empty_board) & square_i_bit) != 0;
            if (queen_i_attacks_j != queen_j_attacks_i) {
                std::cout << "Queen symmetry failed between "
                          << square_i << " and " << square_j << "\n";
                return 1;
            }
        }
    }

    int king_attack_square_total = 0;
    int knight_attack_square_total = 0;
    int white_pawn_attack_square_total = 0;
    int black_pawn_attack_square_total = 0;
    int rook_attack_square_total = 0;
    int bishop_attack_square_total = 0;
    int queen_attack_square_total = 0;

    for (int square = 0; square < 64; ++square) {
        king_attack_square_total += popcount(attack_table.king_attacks[square]);
        knight_attack_square_total += popcount(attack_table.knight_attacks[square]);
        white_pawn_attack_square_total +=
            popcount(attack_table.pawn_attacks[White][square]);
        black_pawn_attack_square_total +=
            popcount(attack_table.pawn_attacks[Black][square]);
        rook_attack_square_total +=
            popcount(get_rook_attacks(square, empty_board));
        bishop_attack_square_total +=
            popcount(get_bishop_attacks(square, empty_board));
        queen_attack_square_total +=
            popcount(get_queen_attacks(square, empty_board));
    }

    std::cout << "Total attacking squares:\n";
    std::cout << "King: " << king_attack_square_total << "\n";
    std::cout << "Knight: " << knight_attack_square_total << "\n";
    std::cout << "White pawns: " << white_pawn_attack_square_total << "\n";
    std::cout << "Black pawns: " << black_pawn_attack_square_total << "\n";
    std::cout << "Rook: " << rook_attack_square_total << "\n";
    std::cout << "Bishop: " << bishop_attack_square_total << "\n";
    std::cout << "Queen: " << queen_attack_square_total << "\n";

    assert(king_attack_square_total == 420);
    assert(knight_attack_square_total == 336);
    assert(white_pawn_attack_square_total == black_pawn_attack_square_total);
    assert(white_pawn_attack_square_total == 98);
    assert(rook_attack_square_total == 896);
    assert(bishop_attack_square_total == 560);
    assert(queen_attack_square_total == 1456);

    return 0;
}