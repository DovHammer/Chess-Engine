#include "Attacks.hpp"
#include "Helpers.hpp"
#include "Board.hpp"
#include <cassert>

int main()
{
    AttackTable attack_table = init_attacks();

    print_bitboard(attack_table.king_attacks[25]);
    print_bitboard(attack_table.pawn_attacks[Black][25]);

    const U64 expected_king_e5 =
        text_to_hex("d4") | text_to_hex("e4") | text_to_hex("f4") |
        text_to_hex("d5") | text_to_hex("f5") |
        text_to_hex("d6") | text_to_hex("e6") | text_to_hex("f6");
    const U64 expected_white_pawn_d5 =
        text_to_hex("c6") | text_to_hex("e6");
    const U64 expected_black_pawn_d5 =
        text_to_hex("c4") | text_to_hex("e4");
    const U64 expected_knight_c3 =
        text_to_hex("a2") | text_to_hex("a4") | text_to_hex("b1") |
        text_to_hex("b5") | text_to_hex("d1") | text_to_hex("d5") |
        text_to_hex("e2") | text_to_hex("e4");

    assert(attack_table.king_attacks[36] == expected_king_e5);
    assert(attack_table.pawn_attacks[White][35] == expected_white_pawn_d5);
    assert(attack_table.pawn_attacks[Black][35] == expected_black_pawn_d5);
    assert(attack_table.knight_attacks[18] == expected_knight_c3);

    assert(attack_table.king_attacks[0] ==
           (text_to_hex("a2") | text_to_hex("b1") | text_to_hex("b2")));
    assert(attack_table.knight_attacks[7] ==
           (text_to_hex("f2") | text_to_hex("g3")));
    assert(attack_table.pawn_attacks[White][7] == text_to_hex("g2"));
    assert(attack_table.pawn_attacks[Black][15] == text_to_hex("g1"));
    return 0;
}