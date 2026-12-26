#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>

int SDL_main(int argc, char *argv[]){
    if(SDL_Init(SDL_INIT_VIDEO) != true){
        printf("ERROR INITIALIZING SDL:- %s ", SDL_GetError());
    }
    else{
        SDL_Window *win = SDL_CreateWindow("CHIP8", 660, 340, 0);
        SDL_Renderer *sr = SDL_CreateRenderer(win, NULL);
        SDL_FRect box;
        //define box attributes
        box.w = 10; 
        box.h = 10; 
        box.x = 0;
        box.y = 0; 

        SDL_SetRenderDrawColor(sr, 0,0,0,0);
        SDL_RenderClear(sr);
        //outline rect
        SDL_SetRenderDrawColor(sr, 200 , 30 , 200, SDL_ALPHA_OPAQUE);
        SDL_RenderRect(sr, &box);
        SDL_SetRenderDrawColor(sr, 150 , 20 , 30, SDL_ALPHA_OPAQUE);
        //fill up rectangle with color
        SDL_RenderFillRect(sr, &box);
        SDL_RenderPresent(sr);
        while(SDL_PollEvent);
    }
    return 0;
}