#include <stdio.h>
#include <stdint.h>

int main(){

    uint16_t opcode = 0x6A1F;

    printf("Opcode :- %X", opcode);

    uint8_t fn = opcode >> 12; //shift bits 12 place to right and fill now empty spaces  with 0
    printf("\n Instruction :- %X", fn);

    uint8_t x = (opcode & 0x0F00) >> 8;
    printf("\n Register number :- %X", x);

    uint8_t y = (opcode & 0x00F0) >> 4;
    printf("\n Second register number :- %X", y);

    uint8_t N = (opcode & 0x000F) ;
    printf("\n Last nibble :- %X", N);

    uint8_t NN = (opcode & 0x00FF) ;
    printf("\n Last byte :- %X", NN);

    uint16_t NNN = (opcode & 0x0FFF) ; // cant fit in uint8_t
    printf("\n last 12 bits :- %X", NNN);

    return 0;
}