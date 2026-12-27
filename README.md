# Chess Bot Project

## Overview

The chess bot will be made up of the following peices:

1) Board Representation
2) Search
3) Evaluation
4) UCI and Time Management
5) Testing

### Board Representation
The board will be represented by a BitBoard, which allows for many bitwise operations on the chess board. The basic idea is to represent a chess board by 64 bits (one for each square). For each piece, we can encode the postitions as a one on the represented square. The square a1 is represented by the first bit in the bitboard. For example, the starting position of white pawns is a row of 1's in the second to last byte (not the second!) while for black it is a row of pawns in the second byte. The positions of all the pawns can be found by applying an or to the black and white pawns. 
This project uses a 6 peice-type and 2 color bitboards representation. That is, 6 bit boards for the 6 types of pieces (regardless of color) and 2 bit boards for the white and black colors. Bitwise operations are used to locate specific pieces (e.g. white pawns's bit board is pawn & white).
An additional array with the locations of each piece on the board will be used to improve lookup times (REMEMBER TO TEST FOR CONSISTENCY!!!!)
Perft will be used for testing. 

## Files

### Board Files
Contains a struct for board. There are two array fields, one for the bitboards of each piece, one for the bitboards of each color. A helper function text to hex is also defined, which is used for the board set up method, which inititializes the starting posistion fo a chessboard. There is a Color field (color and piece being enumerated) for the color of the side who's turn it is to move. There are game logic fields as well: A castling rights field, an en passant field (which holds the square that will be jumped to on en passant), and a half move clock field (keeps track of how many half move there were for the fifty move rule). Data types were chosen for preformance and readability. 
Board contains two functions used to convert between FEN strings and Board objects. A FEN string is a way of representing a chess board in a string. The ranks are described starting from rank 8 and going to rank 1. each rank is seperated with a '/'. Each Piece is identified by an uppercase letter ('N' for knight, the rest are first letters). White peices are upper case, black lower case. Empty squares are denoted by a number (the number of empty squares). Following a space, active color is denoted w/b castling is denoted case and side, en passant square is given algebraic notation or -, half move clock and full move number are denoted as well. e.g. after 1.e4: "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1".
 Board contains one function which outputs which piece is on a given square of a given board.
 ### Move Files
Move contains two structs. One struct (Move) contains the important data of a move in its fields. Those are, where the move was from and where it goes to; which piece was moved; if a piece was captured or promoted; if the move was an en_passant or a castle. The fields are stored in unsigned 8 bit integers, except the final two which are bools. The data types were chosen for conveniance later on. The other struct (MoveList) contains an array of moves, and a count of the number of moves that can be made. It also has a function which pushes a move onto the array. 
Move has a function that makes a move on a baord. That is, it takes in a board and outputs a bourd with the fields updated due to the consequences of the move (e.g. capturing a piece changes the location of the pieces). The board is copied instead of mutated becuase we will require to go back and forth between board positions. 
### Attack Files
The attack files contain a struct AttackTable which holds the possible squares a given piece can attack on a given square. It also has a function which calculates these attacks. 

## Move Generation
Next we generate legal moves, so we can know what to search over. 
The legal moves will be made in two steps to reduce bugs and ease the coding proccess.
First, generate moves based on how each piece moves, ignoring if this violates the rules of chess.
Then, eliminate all moves that violate the rules.
