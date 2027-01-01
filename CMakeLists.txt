cmake_minimum_required(VERSION 3.16)
project(chess_bot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

enable_testing()

add_library(chessLib
    src/Helpers.cpp
    src/Board.cpp
    src/Move.cpp
    src/Attacks.cpp
    src/MoveGen.cpp
    src/simple_eval.cpp
    src/Minimax.cpp
    src/UCI.cpp
)

target_include_directories(chessLib PUBLIC include)
target_compile_options(chessLib PRIVATE -Wall -Wextra -Wpedantic)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(chessLib PUBLIC -fsanitize=address,undefined)
    target_link_options(chessLib PUBLIC -fsanitize=address,undefined)
endif()

add_executable(board_test tests/board_test.cpp)
target_link_libraries(board_test PRIVATE chessLib)
add_test(NAME board_test COMMAND board_test)

add_executable(move_test tests/move_test.cpp)
target_link_libraries(move_test PRIVATE chessLib)
add_test(NAME move_test COMMAND move_test)

add_executable(attack_test tests/attack_test.cpp)
target_link_libraries(attack_test PRIVATE chessLib)
add_test(NAME attack_test COMMAND attack_test)

add_executable(perft_test tests/perft_test.cpp)
target_link_libraries(perft_test PRIVATE chessLib)
# add_test(NAME perft_test COMMAND perft_test)

add_executable(eval_test tests/eval_test.cpp)
target_link_libraries(eval_test PRIVATE chessLib)
add_test(NAME eval_test COMMAND eval_test)

add_executable(minimax_test tests/minimax_test.cpp)
target_link_libraries(minimax_test PRIVATE chessLib)
add_test(NAME minimax_test COMMAND minimax_test)

add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE chessLib)
