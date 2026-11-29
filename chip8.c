#include <stdio.h>
#include <stdint.h> //this header provides fixed length integers like 8, 16 bits , etc...
#include <string.h> //for memset()

#define RAM_SIZE 4096
#define REGISTER_COUNT 16
#define STACK_SIZE 16
#define KEY_COUNT 16
#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 32

struct chip8{
   uint8_t RAM[RAM_SIZE];   // 4 kb of ram
   uint8_t V[REGISTER_COUNT];   //16 general purpose registers... i have no idea what it means rn
   uint16_t I; //index register probably points to registers...

   uint16_t pc;     //program counter 
   uint16_t stack[STACK_SIZE]; //stack for function calling and value return
   uint8_t sp; //stack pointer
   uint8_t dt; //delay_timer
   uint8_t st; //sound timer
   uint8_t display[DISPLAY_WIDTH][DISPLAY_HEIGHT]; //grid representing each pixel on display
   uint8_t keys[KEY_COUNT]; // keypad keys
}; 

void chip8_init(struct chip8 *c){
   memset(c, 0, sizeof(*c));
   c -> pc = 0x200;    //pretend that first 512 bytes are occupied by the interpreter
}

