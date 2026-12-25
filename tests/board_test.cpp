#include "Board.hpp"
#include "Helpers.hpp"
#include <string>

int main(){
    //Declaration Test
    Board board;

    //Set up test
    board.set_up();
    print_Board(board);
    if ((board.side_to_move != White)) return 1;
    if ((board.castle_rights & 0b1111) != 0b1111) return 1;
    if (board.en_passant != -1) return 1;
    if (board.half_move_clock != 0) return 1;
    if (board.full_move_number != 1) return 1;

    //////////////////// FEN TESTS ///////////////////////////////////

    //FEN loader test
    std::string_view FEN1 = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    std::string_view FEN2 = "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1";
    std::string_view FEN3 = "rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq c6 0 2";
    std::string_view FEN4 = "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 b - - 5 30";

    Board board1 = load_fen(FEN1);
    Board board2 = load_fen(FEN2);
    Board board3 = load_fen(FEN3);
    Board board4 = load_fen(FEN4);

    print_Board(board1); print_Board(board2); print_Board(board3); print_Board(board4);

    //To Fen Test
    std::string NFEN1 = to_fen(board1);
    std::string NFEN2 = to_fen(board2);
    std::string NFEN3 = to_fen(board3);
    std::string NFEN4 = to_fen(board4);

    if (NFEN1 != FEN1 or NFEN2 != FEN2 or NFEN3 != FEN3 or NFEN4!= FEN4) return 1;
    return 0;
}