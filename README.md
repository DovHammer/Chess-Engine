# Chess Bot Project

## Overview

The chess bot will be made up of the following peices:

1) Board Representation
2) Search
3) Evaluation
4) UCI and Time Management
5) Testing

## Board Representation
The board will be represented by a BitBoard, which allows for many bitwise operations on the chess board. The basic idea is to represent a chess board by 64 bits (one for each square). For each piece, we can encode the postitions as a one on the represented square. The square a1 is represented by the first bit in the bitboard. For example, the starting position of white pawns is a row of 1's in the second to last byte (not the second!) while for black it is a row of pawns in the second byte. The positions of all the pawns can be found by applying an or to the black and white pawns. 
This project uses a 6 peice-type and 2 color bitboards representation. That is, 6 bit boards for the 6 types of pieces (regardless of color) and 2 bit boards for the white and black colors. Bitwise operations are used to locate specific pieces (e.g. white pawns's bit board is pawn & white).
An additional array with the locations of each piece on the board will be used to improve lookup times (REMEMBER TO TEST FOR CONSISTENCY!!!!)
Perft will be used for testing. 

## Files

# Board File
Contains a struct for board. There are two array fields, one for the bitboards of each piece, one for the bitboards of each color. A helper function text to hex is also defined, which is used for the board set up method, which inititializes the starting posistion fo a chessboard. There is a Color field (color and piece being enumerated) for the color of the side who's turn it is to move. There are game logic fields as well: A castling rights field, an en passant field (which holds the square that will be jumped to on en passant), and a half move clock field (keeps track of how many half move there were for the fifty move rule). Data types were chosen for preformance and readability. 
Board contains two functions used to convert between FEN strings and Board objects. A FEN string is a way of representing a chess board in a string. The ranks are described starting from rank 8 and going to rank 1. each rank is seperated with a '/'. Each Piece is identified by an uppercase letter ('N' for knight, the rest are first letters). White peices are upper case, black lower case. Empty squares are denoted by a number (the number of empty squares). Following a space, active color is denoted w/b castling is denoted case and side, en passant square is given algebraic notation or -, half move clock and full move number are denoted as well. e.g. after 1.e4: "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1".
 
