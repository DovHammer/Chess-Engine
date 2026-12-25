#include "Board.hpp"
#include "Helpers.hpp"
#include <cctype>
#include <sstream>
#include <string>
#include <cassert>

/* We will use LERF
 * a1->bit 0; b1->bit 1; a2->bit 8;
 * Therefore, bit rf = r*8 +f where r is rank, f is file
*/


U64 text_to_hex(std::string_view position)
{
    assert(position.size() == 2);
    char file = position[0];
    char rank = position[1];

    //Calculate rf
    int f = file - 'a';
    int r = rank - '1';
    int rf = r*8+f;

    //Ensure 64 bit 
    return 1ULL << rf;
    
}
//Converts FEN to a Board 
//e.g. after 1.e4: "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1".
//begins at a8 then b8 ... then a7 etc. 
Board load_fen(std::string_view fen)
{

    std::istringstream iss{std::string(fen)};
    std::string piece_placement, turn, castling, ep;
    int half_move = 0;
    int full_move = 1;
    //Split the string by white space (converts strings to digits automatically)
    iss >> piece_placement >> turn >> castling >> ep >> half_move >> full_move;
    
    Board board {};
    board.castle_rights = 0;
    //Piece placement parsing
    int r = 7;
    int f = 0;
    int position = 56;    
    for (char ch : piece_placement){
        position = r*8 + f;
        //skip empty spaces
        if (std::isdigit(ch)) {
            f += ch-'0';
            continue;
        }

        //Rank jumping
        if (ch == '/'){
            f = 0;
            --r;
            continue;
        }

        //place pieces
        if (std::isalpha(ch)){
            ++f;
            Pieces piece_type;
            switch (ch) {
            case 'K': piece_type = K; break;
            case 'Q': piece_type = Q; break;
            case 'R': piece_type = R; break;
            case 'B': piece_type = B; break;
            case 'N': piece_type = N; break;
            case 'P': piece_type = P; break;
            case 'k': piece_type = K; break;
            case 'q': piece_type = Q; break;
            case 'r': piece_type = R; break;
            case 'b': piece_type = B; break;
            case 'n': piece_type = N; break;
            case 'p': piece_type = P; break;
            default: continue;
            }
            //White pieces
            if(std::isupper(ch)) {
                board.pieces[piece_type] |= (1ULL << position);
                board.colors[White] = board.colors[White] | (1ULL << position);
            }
            //Black colored piece
            else {
                board.pieces[piece_type] |= (1ULL << position);
                board.colors[Black] = board.colors[Black] | (1ULL << position);
            }            
        }

    }

    //Turn parsing
    if (turn == "w") board.side_to_move = White;
    else board.side_to_move = Black;

    //Castling Parsing
    for (char c : castling){
        if(c == 'K') board.castle_rights |= 0b0001;
        else if (c == 'Q') board.castle_rights |= 0b0010;
        else if (c == 'k') board.castle_rights |= 0b0100;
        else if (c == 'q') board.castle_rights |= 0b1000;
    }

    //En Passant Parsing
    if (ep == "-") board.en_passant = -1;
    else{
        assert(ep.size() == 2);
        int f = ep[0] - 'a';
        int r = ep[1] - '1';
        int rf = r*8 +f;
        board.en_passant = rf;
    }
    
    board.half_move_clock = half_move;
    board.full_move_number = full_move;

    return board;
}

std::string to_fen(const Board& board)
{
    std::string out;
    int empty_space = 0;

    constexpr std::string_view WhitePieces = "KQRBNP";
    constexpr std::string_view BlackPieces = "kqrbnp";


    //Board Setup Information
    for (int r = 7; r>=0; --r){
        for (int f = 0; f<8; ++f){
            int rf = r*8 +f;
            U64 square = 1ULL << rf;
            //Empty Space Logic
            if (((board.colors[White] | board.colors[Black]) & square) == 0){
                empty_space += 1;
                continue;
            }
            //Piece Logic
            for (int pc = 0; pc < pieceCount; ++pc){
                if (empty_space>0) out += static_cast<char>('0'+empty_space);
                empty_space = 0;
                if ((board.pieces[pc] & square) == 0) continue;
                (board.colors[White] & square) != 0  ? out += WhitePieces[pc] : out += BlackPieces[pc];
            }
        }
        //End of File Logic
        if (empty_space>0) out += static_cast<char>('0'+empty_space);
        empty_space = 0;
        if (r != 0) out += "/" ;
    }
    out += " ";
    //Side To Move Logic
    (board.side_to_move == White) ? out+="w" : out+="b";
    out += " ";
    //Castling Rights Logic
    if ((board.castle_rights & 0b0001) != 0) out+="K";
    if ((board.castle_rights & 0b0010) != 0) out+="Q";
    if ((board.castle_rights & 0b0100) != 0) out+="k";
    if ((board.castle_rights & 0b1000) != 0) out+='q';
    if ((board.castle_rights == 0)) out+= '-';
    out += " ";
    //En Passant Logic
    if (board.en_passant == -1) out += "-";
    else{
        int file = board.en_passant % 8;
        int rank = (board.en_passant - file) / 8;
        out += ('a' + file);
        out += ('1' + rank);
    }
    out += " ";
    //Counts
    out += std::to_string(board.half_move_clock);
    out += " ";
    out += std::to_string(board.full_move_number);
    
    return out;
        
}

U8 piece_at_square(const Board& board, int square){
    assert(square>=0 and square<64);
    //Check each piece
    for (U8 i = K; i<pieceCount; ++i){
        if ((board.pieces[i] & (1ULL<<square) ) != 0) return i;
    }
    return No_Piece;
}