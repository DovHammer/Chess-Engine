#include "Board.hpp"
#include "Helpers.hpp"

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

    return 0;
}