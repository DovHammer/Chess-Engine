#include "Board.hpp"
#include "Move.hpp"
#include "Types.hpp"

#include <iostream>

namespace {

bool has_piece(const Board& board, Colors color, Pieces piece, int square)
{
    const U64 square_bit = 1ULL << square;
    return (board.colors[color] & square_bit) != 0 &&
           (board.pieces[piece] & square_bit) != 0;
}

bool board_invariants_hold(const Board& board)
{
    if ((board.colors[White] & board.colors[Black]) != 0) {
        return false;
    }

    U64 all_pieces = 0;
    for (int first = 0; first < pieceCount; ++first) {
        all_pieces |= board.pieces[first];
        for (int second = first + 1; second < pieceCount; ++second) {
            if ((board.pieces[first] & board.pieces[second]) != 0) {
                return false;
            }
        }
    }

    return all_pieces == (board.colors[White] | board.colors[Black]);
}

bool knight_takes_knight_test()
{
    Board board = load_fen("4k3/8/8/8/8/5n2/8/4K1N1 w - - 0 1");
    const Move move{6, 21, N, N};

    const Board next = make_move(board, move);

    if (has_piece(next, White, N, 6)) return false;
    if (!has_piece(next, White, N, 21)) return false;
    if (has_piece(next, Black, N, 21)) return false;
    if (next.half_move_clock != 0) return false;
    if (next.side_to_move != Black) return false;
    return board_invariants_hold(next);
}

bool en_passant_test()
{
    Board board = load_fen("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1");
    const Move move{36, 43, P, P, No_Piece, true, false};

    const Board next = make_move(board, move);

    if (has_piece(next, White, P, 36)) return false;
    if (!has_piece(next, White, P, 43)) return false;
    if (has_piece(next, Black, P, 35)) return false;
    if (next.en_passant != -1) return false;
    if (next.half_move_clock != 0) return false;
    if (next.side_to_move != Black) return false;
    return board_invariants_hold(next);
}

bool castling_test()
{
    Board board = load_fen("4k3/8/8/8/8/8/8/R3K2R w KQ - 0 1");
    const Move move{4, 6, K, No_Piece, No_Piece, false, true};

    const Board next = make_move(board, move);

    if (!has_piece(next, White, K, 6)) return false;
    if (has_piece(next, White, K, 4)) return false;
    if (!has_piece(next, White, R, 5)) return false;
    if (has_piece(next, White, R, 7)) return false;
    if ((next.castle_rights & 0b0011) != 0) return false;
    if (next.side_to_move != Black) return false;
    return board_invariants_hold(next);
}

bool rook_takes_rook_test()
{
    Board board = load_fen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 7 1");
    const Move move{0, 56, R, R};

    const Board next = make_move(board, move);

    if (has_piece(next, White, R, 0)) return false;
    if (!has_piece(next, White, R, 56)) return false;
    if (has_piece(next, Black, R, 56)) return false;
    if (next.castle_rights != 0b0101) return false;
    if (next.half_move_clock != 0) return false;
    if (next.side_to_move != Black) return false;
    return board_invariants_hold(next);
}

bool promotion_test()
{
    Board board = load_fen("4k3/P7/8/8/8/8/8/4K3 w - - 0 1");
    const Move move{48, 56, P, No_Piece, Q};

    const Board next = make_move(board, move);

    if (has_piece(next, White, P, 48)) return false;
    if (has_piece(next, White, P, 56)) return false;
    if (!has_piece(next, White, Q, 56)) return false;
    if (next.half_move_clock != 0) return false;
    if (next.en_passant != -1) return false;
    if (next.side_to_move != Black) return false;
    return board_invariants_hold(next);
}

bool quiet_move_test()
{
    Board board = load_fen("4k3/8/8/8/8/5N2/8/4K3 w - - 7 1");
    const Move move{21, 38, N};

    const Board next = make_move(board, move);

    if (has_piece(next, White, N, 21)) return false;
    if (!has_piece(next, White, N, 38)) return false;
    if (next.half_move_clock != 8) return false;
    if (next.en_passant != -1) return false;
    if (next.full_move_number != 1) return false;
    if (next.side_to_move != Black) return false;
    return board_invariants_hold(next);
}

bool double_pawn_push_test()
{
    Board board = load_fen("4k3/8/8/8/8/8/4P3/4K3 w - - 5 3");
    const Move move{12, 28, P};

    const Board next = make_move(board, move);

    if (has_piece(next, White, P, 12)) return false;
    if (!has_piece(next, White, P, 28)) return false;
    if (next.en_passant != 20) return false;
    if (next.half_move_clock != 0) return false;
    if (next.full_move_number != 3) return false;
    if (next.side_to_move != Black) return false;
    return board_invariants_hold(next);
}

bool black_move_test()
{
    Board board = load_fen("4k3/8/8/8/8/5n2/8/4K3 b - - 9 4");
    const Move move{21, 38, N};

    const Board next = make_move(board, move);

    if (has_piece(next, Black, N, 21)) return false;
    if (!has_piece(next, Black, N, 38)) return false;
    if (next.en_passant != -1) return false;
    if (next.half_move_clock != 10) return false;
    if (next.full_move_number != 5) return false;
    if (next.side_to_move != White) return false;
    return board_invariants_hold(next);
}

} // namespace

int main()
{
    struct Test {
        const char* name;
        bool (*run)();
    };

    const Test tests[] = {
        {"Knight takes knight", knight_takes_knight_test},
        {"En passant", en_passant_test},
        {"Castling", castling_test},
        {"Rook takes rook", rook_takes_rook_test},
        {"Promotion", promotion_test},
        {"Quiet move", quiet_move_test},
        {"Double pawn push", double_pawn_push_test},
        {"Black move", black_move_test},
    };

    bool passed = true;
    for (const Test& test : tests) {
        if (!test.run()) {
            std::cerr << test.name << " test failed\n";
            passed = false;
        }
    }

    return passed ? 0 : 1;
}
