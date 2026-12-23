#include "Board.hpp"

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
