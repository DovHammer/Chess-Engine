#include "Attacks.hpp"
#include <cstdlib>

/*
 * Pawns - Pawns attack forward diagonally. That is north for white pawns, south for black.
 * ne->+9, nw->+7
 * Kings - Can attack anywhere in a one square radius. 
 * +-1, +7,8,9,-(9,8,7)
 * Knights - Can attack in an L shape. That is two north/south and one east/west or two east/west
 * and one north/south. 
 * ne -> +17, nw -> +15; se -> -15, sw -> -17; en -> +10; es -> -6; wn -> +6, ws -> -10; 
 */
AttackTable init_attacks(){
    AttackTable table {}; 
    
    //Offsets for the possible moves of each piece
    std::array<int,8> king_offsets{9,8,7,-1,1,-7,-8,-9};
    std::array<int,8> knight_offsets{17,15,-15,-17,10,-6,6,-10};
    std::array<int,2> white_pawn_offsets{9,7};
    std::array<int,2> black_pawn_offsets {-7,-9};


    for (int r = 0; r<8; ++r){
        for(int f = 0; f<8; ++f){
            int square = r*8 + f;            
            //King Logic
            for (int offset : king_offsets){
                int target = square + offset;
                //Checks for south, north or east/west overflow respectivly
                if (target>=0 and target<64 and std::abs((target%8)-f) <=1){
                    table.king_attacks[square] |= (1ULL << target);
                }
            }
            //Knight Logic
            for (int offset : knight_offsets){
                int target = square + offset;
                //The largest knight jump is two, hence the file distance must be
                if (target>=0 and target<64 and std::abs((target%8)-f) <=2){
                    table.knight_attacks[square] |= (1ULL << target);
                }
            }
            //Pawn Logic
            for (int offset : white_pawn_offsets){
                int target = square +offset;
                if (target>=0 and target<64 and std::abs((target%8)-f) <=1){
                    table.pawn_attacks[White][square] |= (1ULL << target);
                }
            }
            for (int offset : black_pawn_offsets){
                int target = square + offset;
                if (target>=0 and target<64 and std::abs((target%8)-f) <=1){
                    table.pawn_attacks[Black][square] |= (1ULL << target);
                }
            }
        }
    }
    return table;
}