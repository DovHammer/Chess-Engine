#include <iostream>
#include <bit>
#include <cstdint>
typedef uint64_t U64;   //unsigned 64 bit integer

int main()
{   
    /* We will use LERF
     * a1->bit 0; b1->bit 1; a2->bit 8;
     * Therefore, rf = r*8 +f where r is rank, f is file
    */

    U64 board = 0ULL;  //Empty Board (64 zero bits)
    
    //visualize the board. 
    std::cout << "   a b c d e f g h" << std::endl;
    for (int r = 0; r<8; ++r){
        std::cout << "R" << 8-r << " ";
        for(int f= 7; f>=0; --f){
            int RF = r*8 +f;
            U64 square = 1ULL << RF;
            if ((square & board) != 0) std::cout << 1 << " ";
            else std::cout << 0 << " ";
        }
        std::cout << std::endl;
    }
    return 0;

}
