# Bitboard Chess Engine
A UCI chess engine built from scratch in C++20. Uses eight bitboards, one for each piece type and one for each of the two colors; Alpha-Beta search with Quiescence and MVV-LVA move ordering; and CMake verification. Board evaluation is done heuristically, using material counts and Piece-Square tables. A UCI loop is used to make the engine playable with GUIs like Pychess and testable. 
The project uses CMake and unit tests. 

![The engine in PyChess](docs/pychess.png)


## Verification and Benchmarks
1. **Elo Estimation:** 500 matches against Stockfish 1750 on depth 5. 203W/226L/71D. Estimated Elo of 1734 +- 26.26.  
2. **UCI Compliance:** Passed 39/39 fastchess UCI compliance checks. 
3. **Perft verification and speed:** Matches across 19 tests. 26,244,005 nodes searched in 1.963 s.
4. **Self-Play:** Depth 4 vs Depth 3, resulting in 4W/0L/8D. +120.41 Elo +- 75.26 gain over depth 3.
5. **Anchor Match:** Depth 4 vs Stockfish depth 1. 5W/5L/2D. 
6. **CMake:** All targets built cleanly.

## Architecture and Design 
**Piece Position and Board:** Six piece type bitboards and two color bitboards. Bitboards were used for performance and ease of access. To avoid bugs, a mailbox was not used. The board was represented by a board struct, holding the eight bitboards as well as metadata. 

**Moves and Attacks:** Moves are represented by a move struct, holding the data implicit in a move. Moves are executed on a board through copy-make. This is used to avoid unmake bugs. The possible attacks for non-sliding moves are precalculated for performance. Since slider attacks are board dependent, they are calculated for each board. Magic bitboards were not used.

**Legal Move Generation:** A movelist is generated in a two stage process. First, all pseudo-legal moves are generated. Then, moves that open up a check on the king are removed. This allows for checking of edge cases without greatly increasing the complexity of the code. 

**Search:** The Negamax search algorithm is used as chess is a zero sum game. Alpha-Beta pruning, Quiescence search, MVV-LVA move ordering, and mate-distance scoring is used to enhance the search.

## Project Layout
Types.hpp - Type aliases, piece values, piece-square tables, and enums.

Board.hpp / .cpp - Board struct and setup method. Functions to turn a text position into a hex 
position (text_to_hex), FEN strings into Board structs (load_fen), Board structs into FEN strings (to_fen), and to identify a piece on a square on a given board (piece_at_square).

Attacks.hpp / .cpp - An attack table struct. Functions to precalculate the attack table for non sliding moves (init_attacks()), calculate sliding moves (get_rook/bishop/queen_attacks), and to determine if a square is attacked (is_square_attacked).

Move.hpp / .cpp - Move and MoveList structs, push move method in MoveList. Functions for 
MVV-LVA scoring (move_value) and to output a board with a move made (make_move).

MoveGen.hpp / .cpp - Functions to calculate all pseudo-legal moves (calc_moves) and to generate the legal ones (generate_legal_moves). 

simple_eval.hpp / .cpp - A function to evaluate a board based on material and Piece-Squares (mini_eval).

Minimax.hpp / .cpp - Functions to perform the recursive minimax search and output a score (mini_max), to perform the search and output the best move (find_best_move), and to search for quiet moves once a search is complete (q_search).

UCI.hpp / .cpp - Functions to run the UCI loop (uci_loop). One to parse "move" input (parse_move), one to parse "position" input (parse_position), one to parse go command (parse_go).

 Helpers.hpp / .cpp - Functions to visualize the board and bitboards. 

 main.cpp - Initializes attack tables and runs the UCI loop.

 tests/ - Unit, property and perft tests. 
 
## Build, Run, and Test
```bash
cmake -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release -j
ctest --test-dir build-release --output-on-failure

# Launch UCI engine
./build-release/main
```

## Future Improvements
1. Time management and time based depth.
2. Zobrist hashing to avoid three-fold repetition and a transposition table.
3. Magic bitboards and mailbox arrays.
4. Neural Network board evaluation.