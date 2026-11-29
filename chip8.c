#include <stdio.h>
#include <stdint.h> //this header provides fixed length integers like 8, 16 bits , etc...
#include <string.h> //for memset()

#define RAM_SIZE 4096
#define REGISTER_COUNT 16
#define STACK_SIZE 16
#define KEY_COUNT 16
#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 32

/*
   How fonts work....
   assume 5 bytes written in a column
   you take the top bits (first 4) of each byte and visualize your number in a 5*4 format 
   so number 0 will look like this
   1111 0000
   1001 0000
   1001 0000
   1001 0000
   1111 0000

   bits set to 1 will be the outline 
   the bottom bits (last 4) of each byte shall be ignored 
   you can technically draw 8*5 font but 4*5 is standard used assumed by the games
   
   so once you have a bits representation, you convert the bytes into hex
   so it will become  
   1111 0000 = f0
   1001 0000 = 90
   1001 0000 = 90
   1001 0000 = 90
   1111 0000 = f0

   so the font now can be represented in an array 
   zero_font = {0xf0, 0x90, 0x90, 0x90, 0xf0}
   and you can then add it to fonset (array of font arrays)
   */

   /* 16 * 5 array representing 0-9 and  0-f (hex values) 
   borrowed from :- 
   https://github.com/eshyong/Chip-8-Emulator/blob/master/chip8.c
   */
   const uint8_t fontset[16][5] = {            
      {0xF0, 0x90, 0x90, 0x90, 0xF0},     //0
      {0x20, 0x60, 0x20, 0x20, 0x70},     // 1
	   {0xF0, 0x10, 0xF0, 0x80, 0xF0},		// 2
	   {0xF0, 0x10, 0xF0, 0x10, 0xF0},		// 3
	   {0x90, 0x90, 0xF0, 0x10, 0x10},		// 4
	   {0xF0, 0x80, 0xF0, 0x10, 0xF0},		// 5
	   {0xF0, 0x80, 0xF0, 0x90, 0xF0},		// 6
	   {0xF0, 0x10, 0x20, 0x40, 0x40},		// 7
	   {0xF0, 0x90, 0xF0, 0x90, 0xF0},		// 8
	   {0xF0, 0x90, 0xF0, 0x10, 0xF0},		// 9
	   {0xF0, 0x90, 0xF0, 0x90, 0x90},		// A
	   {0xE0, 0x90, 0xE0, 0x90, 0xE0},		// B
	   {0xF0, 0x80, 0x80, 0x80, 0xF0},		// C
	   {0xE0, 0x90, 0x90, 0x90, 0xE0},		// D
	   {0xF0, 0x80, 0xF0, 0x80, 0xF0},		// E
	   {0xF0, 0x80, 0xF0, 0x80, 0x80}		// F
   };


struct chip8{
   uint8_t RAM[RAM_SIZE];   // 4 kb of ram
   uint8_t V[REGISTER_COUNT];   //16 general purpose registers... i have no idea how it works rn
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
   memset(c, 0, sizeof(*c)); //set value starting from first address c points to  till size of the struct c is pointer of....

   c -> pc = 0x200;    //assume that first 512 bytes are reserved by the interpreter

   
   //loading the fonset into RAM, the first 80 bytes for simplicity
   memcpy(&c -> RAM[0], &fontset, sizeof(fontset)); //copy every thing starting from the first adddress of fontset till the size of fontset to, in struct whose address is being point by c, at the very first address of RAM array
}


int main(){
   struct chip8 c;
   chip8_init(&c);

   printf("Program Counter = %x", c.pc);
   printf("\nFont of loaded in RAM :- ");
   for (int i = 0; i < 5; i++){
      printf ("%x ", c.RAM[i]);
   }

   return 0;
}


