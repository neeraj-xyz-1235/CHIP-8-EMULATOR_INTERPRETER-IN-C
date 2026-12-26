#include <stdio.h>
#include <stdlib.h> //for rand
#include <time.h>   //for cpu
#include <stdint.h> //this header provides fixed length integers like 8, 16 bits , etc...
#include <windows.h>
#include <string.h> //for memset()

#define RAM_SIZE 4096
#define REGISTER_COUNT 16
#define STACK_SIZE 16
#define KEY_COUNT 16
#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 32
#define P_C 0x200 //512 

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
      {0xF0, 0x90, 0x90, 0x90, 0xF0},     // 0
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
   /*
   CHIP-8 Keypad Layout   |   QWERTY Keyboard Mapping
   ---------------------|--------------------------
   1  2  3  C            |   1  2  3  4
   4  5  6  D            |   Q  W  E  R
   7  8  9  E            |   A  S  D  F
   A  0  B  F            |   Z  X  C  V
   //https://github.com/vajradevam/chip8/blob/main/chip8.c
*/
   //wrting the keymap in order of the digits i.e. 0 to F
   const char keymap[16]= {'X','1','2','3','Q','W','E','A','S','D','Z','C','4','R','F','V'};
   int waiting_for_key = -1;
struct chip8{
   uint8_t RAM[RAM_SIZE];   // 4 kb of ram
   uint8_t V[REGISTER_COUNT];   //16 general purpose registers... i have no idea how it works rn
   uint16_t I; //index register

   uint16_t pc;     //program counter 
   uint16_t stack[STACK_SIZE]; //stack for function calling and value return
   uint8_t sp; //stack pointer
   uint8_t dt; //delay_timer
   uint8_t st; //sound timer
   uint8_t display[DISPLAY_HEIGHT][DISPLAY_WIDTH]; //grid representing each pixel on display
   uint8_t keys[KEY_COUNT]; // keypad keys
}; 

void chip8_init(struct chip8 *c){
   memset(c, 0, sizeof(*c)); //set value starting from first address c points to  till size of the struct c is pointer of....

   c -> pc = P_C;    //assume that first 512 bytes are reserved by the interpreter

   
   //loading the fonset into RAM, the first 80 bytes for simplicity
   memcpy(&c -> RAM[0], &fontset, sizeof(fontset)); //copy every thing starting from the first adddress of fontset till the size of fontset to, in struct whose address is being point by c, at the very first address of RAM array
}

int load_ROM(char filepath[], struct chip8 *c){
   uint8_t ROM_BUFFER[RAM_SIZE - P_C];  
   memset(ROM_BUFFER, 0, sizeof(ROM_BUFFER));

   FILE* fptr = fopen(filepath, "rb");
   if (fptr == NULL){
      //printf("\nFailed to open the file");
      return -1;
   }
   else{
      fseek(fptr, 0, SEEK_END);  //set the file ptr to the end of file
      long int file_size = ftell(fptr);  //how far is the ptr from start? i.e. the size of the file
      // using long int just in  case the value is too large for int

      if (file_size > (RAM_SIZE-P_C)){  //file size must be less than the size available after the reserved addresses for the interpreter
         //printf("\nfile too large!");
         return -1;
      }
      else{
         fseek(fptr, 0, SEEK_SET);        //set the pointer to start of file
         int result = fread(ROM_BUFFER, file_size, 1, fptr); //read to rom buffer, the
         if (result <= 0){
            //printf("\nEmpty file or Error reading from the file "); 
            return -1;
         }
         //printf("\nPrinting the buffer....\n");
         for (int i = 0; i < file_size; i+=2){
            
            //printf("\naddresses %d to %d : %02X %02X", i , i+1, ROM_BUFFER[i], ROM_BUFFER[i+1]); ////printing the buffer for temperorary purpose
            
         }
         memcpy(&c -> RAM[P_C], &ROM_BUFFER[0], sizeof(ROM_BUFFER)); //same as fontset loading except this time it starts at byte 512
         //printf("\nROM Loaded!");      
         //printf("\nPrinting RAM from address 512\n");
          for (int i = 512; i < 612; i+=4){
            //printf("\naddresses %d to %d : %02X %02X %02X %02X", i, i+3, c -> RAM[i], c -> RAM[i+1], c -> RAM[i+2], c -> RAM[i+3]); ////printing the RAM for temperorary purpose
            
         }

      }
   }
   fclose(fptr);
   return 0;
}

uint16_t fetch(struct chip8 *c){
   
   if (c -> pc > RAM_SIZE - 2){
      //printf("\nProgram counter exceeds the ram limit....!"); //dont let pc exceed and cause array out of bounds
      return 0x000;
   }

   /* lets take 0xA22A at 0x130 and 0x131 as example. 
      because the ram stores only on byte per memory address, the opcode will be split into to 2 parts
      A2 will occupy the 0x130 place in RAM
      2A will occupy the 0x131 place in RAM
   */
 
   uint16_t opcode = c -> RAM[c -> pc] << 8; //fetch the first half and add 8 extra bits by shifting the number to left
   // so it becomes 0xA200 instead of 0x00A2

   opcode = opcode | c -> RAM[c -> pc+1];  //fetch second half which is at the next place in RAM
   //and run OR bit operation with it so that in bottom byte, where in 0x2A is one, the bit becomes one or else it remains zero
   // because in OR 0 | 0 = 0 and 0 | 1 = 1 and 1 | 1 = 1

   c -> pc = c -> pc+2; //advance the program counter by 2 so it is pointing at top byte of the next opcode
   
   //here...

   return opcode;
}
void display(struct chip8 *c){

   //printf("\nGrid:-\n\n");
   for (int i = 0; i < DISPLAY_HEIGHT; i++){
      for(int j = 0; j < DISPLAY_WIDTH; j++){
         if(c -> display[i][j] == 1){
            printf("# ");
         }
         else if(c -> display[i][j] == 0){
            printf("  ");
         }
         else{
            printf("[]");
         }
      }
      printf("\n");
   }
}

int execute(uint16_t opcode, struct chip8 *c){
   int result;
   uint8_t digit;
   //spliting the opcode 

   //printf("\nOpcode :- %04X", opcode);

   uint8_t fn = opcode >> 12; //shift bits 12 place to right and fill now empty spaces  with 0
   uint8_t x = (opcode & 0x0F00) >> 8;
   uint8_t y = (opcode & 0x00F0) >> 4;
   uint8_t N = (opcode & 0x000F) ;
   uint8_t NN = (opcode & 0x00FF) ;
   uint16_t NNN = (opcode & 0x0FFF) ; // cant fit in uint8_t

   //keeping the cases empty if dont have anything
   switch (fn)
   {
   case 0x0:
      switch (opcode){ //only two possible opcodes (ignoring 0nnn, appearently it hands over control form chip-8 interpreter to native code )
         case 0x00E0:   //clear screen
            memset(&c -> display[0][0] , 0, sizeof(c -> display));
            //printf("\nScreen cleared...");
            break;
         case 0x00EE:
            c -> sp--;
            c -> pc = c -> stack[c -> sp];
            //printf("\nReturning from subroutine to %d", NNN);
            break;
         default:
            //printf("\nINVALID OPCODE :- %04X", opcode);
            return -1;
         break;
      }
      break;
   case 0x1:
         c -> pc = NNN;
         //printf("\npc now = %d", NNN);
      break;
   case 0x2: //go to subroutine
         c -> stack[c -> sp] = c -> pc;
         c -> sp++;
         c -> pc = NNN;
         //printf("\nSubroutine called going to %d", NNN);
      break;
   case 0x3:
      if(c -> V[x] == NN){
         c -> pc = c -> pc + 2;
         //printf("\nskiping next opcode cause, v[%d] == %d...", x, NN);
      }
      else{
         //printf("\nNot skipping for 3Xnn");
      }
      break;
   case 0x4:

      if(c -> V[x] != NN){
         c -> pc = c -> pc + 2;
         //printf("\nskiping next opcode cause, v[%d] != %d...", x, NN);
      }
      else{
         //printf("\nNot skipping for 4Xnn");
      }
      break;
   case 0x5:
      switch (N){
            case 0x0:
            if(c -> V[x] == c -> V[y]){
               c -> pc = c-> pc + 2;
               //printf("\nskiping next opcode cause, v[%d] == v[%d]...", x, y);
            }
            else{
               //printf("\nNot skipping for 5XY0");
            }
            break;
            default:
              //printf("\nINVALID OPCODE :- %04X", opcode);
              return -1;
            break;
         }
      break;
   case 0x6:
         c -> V[x] = NN;
         //printf("\nRegister[%d] = %d", x, c->V[x]);
      break;
   case 0x7:
         c -> V[x] = c -> V[x] + NN;
         //printf("\nv[%d] + %d = %d", x, NN, c -> V[x]); 
      break;
   case 0x8:
      switch (N){
            case 0x0:
               c -> V[x] = c -> V[y];
               //printf("\nsetting value of V[%d] to V[%d]", x,y);
               break;
            case 0x1:
            c -> V[x] = c -> V[x] | c -> V[y];
            //printf("\nsetting value of V[%d]= V[%d] | V[%d]", x,x,y);
            break;
            case 0x2:
            c -> V[x] = c -> V[x] & c -> V[y];
            //printf("\nsetting value of V[%d]= V[%d] & V[%d]", x,x,y);
            break;
            case 0x3:
            c -> V[x] = c -> V[x] ^ c -> V[y];
            //printf("\nsetting value of V[%d]= V[%d] ^ V[%d]", x,x,y);
            break;
            case 0x4:
               
               result = c -> V[x] + c -> V[y];
               c -> V[x] = result;
               //printf("\n V[%d] = V[%d] + V[%d]", x,x,y);
               if(result > 255){
                  c -> V[0xF] = 1;
                  //printf("\noverflow flag raised");
               }
               else{
                  c -> V[0xF] = 0;
               }
            break;
            case 0x5:
               result = c -> V[x] - c -> V[y];
               c -> V[x] = result;
               //printf("\n V[%d] = V[%d] - V[%d]", x,x,y);
               if(result < 0){
                  c -> V[0xF] = 0;
                  //printf("\n underflow flag lowered");
               }
               else{
                  c -> V[0xF] = 1;
               }
            break;
            case 0x6:
               result  = c -> V[y] & 1 ;
               c -> V[x] = c -> V[y] >> 1;
               c -> V[0xF] = result;
               
               //printf("\nShifted V[%d] by one bit to right and assigned to V[%d]", y,x);
            break;
            case 0x7:
               result = c -> V[y] - c -> V[x] ;
               c -> V[x] = result;
               //printf("\n V[%d] = V[%d] - V[%d]", x,x,y);
               if(result < 0){
                  c -> V[0xF] = 0;
                  //printf("\n underflow flag raised");
               }
               else{
               c -> V[0xF] = 1;
               }                        
            break;
            case 0xE:
               result = (c -> V[y] >> 7) & 1;
               c -> V[x] = c -> V[y] << 1;               
               c -> V[0xF] = result;
               //printf("\nShifted V[%d] by one bit to left and assigned to V[%d]", y,x);
            break;
            default:
              //printf("\nINVALID OPCODE :- %04X", opcode);
              return -1;
            break;
         }
      break;
   case 0x9:
         switch (N){
            case 0x0:
            if(c -> V[x] != c -> V[y]){
               c -> pc = c-> pc + 2;
               //printf("skiping next opcode cause, v[%d] != v[%d]...", x, y);
            }
            else{
               //printf("\nNot skipping for 9xy0");
            }
            break;
            default:
              //printf("\nINVALID OPCODE :- %04X", opcode);
              return -1;
            break;
         }
      break;
   case 0xA:
         c->I = NNN;
         //printf("\nIndex ptr is now  :- %d" , c->I );
      break;
   case 0xB:
      c-> pc = NNN + c -> V[0];
      //printf("\npc is now %d + v[0]", NNN);
      break;
   case 0xC:
      c -> V[x] = (rand() & NN);
      //printf("V[%d] is now random & NN", x);
      break;
   case 0xD:      //draw sprite of 8*N width starting at V[x] and v[y]
      c -> V[15] = 0; //setting v[0xf] = to zero as it is used to check is the draw sprite is ereasing a pixel..
         for(int i = 0; i < N; i++){   //for every row i.e y pos
            for(int j = 0; j < 8; j++){ // for every col i.e. x pos
               if((c->display[c-> V[y]+i][c -> V[x]+j] == 1) &  (((c -> RAM[c -> I + i] >> (7 - j)) & 1) == 1)){ // if display[x+i][y+j] ==1 and the bit at position is also 1
                  c -> V[15] = 1; // raise the isereased flag
               }

               c->display[c-> V[y]+i][c -> V[x]+j] = c->display[c-> V[y]+i][c -> V[x]+j] ^ ((c -> RAM[c -> I + i] >> (7 - j)) & 1); //to the pixel = the bit xor current pixel value
               
            }
         }

      //printf("\n\ndisplaying....");
      break;
   case 0xE:
         switch (NN){
         case 0x9E:
            result = (c -> V[x] & 0x000F);
            if(c -> keys[result] == 1){
               c -> pc += 2;
            }
            //printf("\n%01X was pressed, skipping next opcode", result);
            break;
         case 0xA1:
            result = (c -> V[x] & 0x000F);
            if(c -> keys[result] == 0){
               c -> pc += 2;
            }
            //printf("\n%01X was not pressed, skipping next opcode", result);
            break;
         default:
            //printf("\nINVALID OPCODE :- %04X", opcode);
            return -1;
            break;
         }
      break;
   case 0xF:
         switch (NN){
         case 0x07:
            c -> V[x] = c -> dt;
            //printf("\nV[%d] is now set to Delay timer ", x);
            break;
         case 0x0A:
            if(waiting_for_key == -1){
               for(int i =0; i < 16; i++){
                  if(c -> keys[i] == 1){
                     waiting_for_key = i;
                     //printf("\nWaiting key is now set = %d", i);
                     break;
                  }
               }
               c -> pc -= 2;
            }
            else if(c -> keys[waiting_for_key] == 0){
               c -> V[x] = waiting_for_key;
               waiting_for_key = -1;
               //printf("\nwaiting key release! ");
            }
            else{
               c -> pc -= 2;
               //printf("\nstill waiting for key :- %d",waiting_for_key);
            }
            break;
         case 0x15:
            c -> dt = c -> V[x];
            //printf("\nDelay timer is now set to V[%d] ", x);
            break;
         case 0x18:
            c -> st = c -> V[x];
            //printf("\nSound timer is now set to V[%d] ", x);
            break;
         case 0x1E:
            c -> I += c -> V[x];
            //printf("\nAdding V[%d] to I", x);
            break;
         case 0x29:
            result = (c -> V[x] & 0x0F);
            c -> I = (result * 5);
            //printf("\nI now points to %d's font", result);
            break;
         case 0x33:
            digit = 0;
            int i = 2;
            result = c -> V[x];
            do{ 
               c -> RAM[c -> I + i] = 0;
               digit = result % 10;
               c -> RAM[c -> I + i] = digit;
               result = (int) result/10;
               i--;
            }while(i >= 0);
            //printf("\n wrote V[%d] to RAM[%d]", x, c-> I);
            break;
         case 0x55: //copy registers to memory
               for(int i = 0; i <= x; i++){
                  c -> RAM[c -> I+i] = c -> V[i];
               }
               c -> I += x+1;
               //printf("\nCopied register till v[%d] to RAM[%d]", x, c->I - x);
            break;
         case 0x65:
               for(int i = 0; i <= x; i++){
                  c -> V[i] = c -> RAM[c -> I+i]  ;
               }
               c -> I += x+1;
               //printf("\nCopied values to V from RAM[%d]", c->I - x);
            break;
         default:
            //printf("\nINVALID OPCODE :- %04X", opcode);
            return -1;
            break;
         }
      break;
   
   default:
   //printf("\nINVALID OPCODE :- %04X", opcode);
            return -1;
      break;
   }
   return 0;
}
void getkeypress(struct chip8 *c){
   short temp =0;
   
   for(int i =0; i < 16 ; i++){
      temp = GetAsyncKeyState(keymap[i])& 0x8000;
      if(temp != 0){
         c -> keys[i] = 1;
         
      }
      else{
         c -> keys[i] = 0;
         
      }
   }
}

int main(int argc, char* argv[]){
   struct chip8 c;
   chip8_init(&c);
   waiting_for_key = -1; 
   int msec = 0; 
   int limit = 10;
   clock_t before = clock();
   uint16_t opcode = 0;
   srand((unsigned int) time(NULL)); //generates random seed based on current time

   //printf("\nProgram Counter = %x", c.pc);
   //printf("\nFont of loaded in RAM :- ");
   for (int i = 0; i < 5; i++){
      //printf("%X ", c.RAM[i]);
   }
   for(int i = 0; i < argc; i++){ // testing how file path is passed through the arguements
      //printf("\narguements passed = %s", argv[i]);

   }
   if (argc != 2){
      //printf("\nInvalid number of arguments");
   }
   else{
      load_ROM(argv[1], &c);
      printf("\033[?25l");
      do {
         
         if(limit > 0){
            
         
         opcode = fetch(&c); //fetch opcode
         execute(opcode, &c); //execute opcode 
         getkeypress(&c);
         }
         limit--;
         clock_t difference = clock() - before; //calculate diff in msec
         msec = difference * 1000 / CLOCKS_PER_SEC;

         if(msec>=16 ){ //at every 16.67 msec, draw frame and increase the timmers
            limit = 10; //resetting the limit
            printf("\033[H");
            display(&c);
            if(c.dt>0){
               c.dt--;
            }
            if(c.st>0){
               c.st--;
            }
            before = clock();
         }
         
      } while (1);
   }

   return 0;
}


