#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <pspctrl.h>
#include <iostream>

int main(int argc, char *argv[])
{
    unsigned int NOW = SDL_GetPerformanceCounter();
    unsigned int LAST = 0;
    float deltaTime = 0;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER);
    SDL_Window * window = SDL_CreateWindow("window", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 480, 272, 0);
    SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Rect square = {216, 96, 34, 64}; 
    SDL_Event event;
    
    SceCtrlData pad;
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    
    int running = 1;

    SDL_Texture* texture = IMG_LoadTexture(renderer, "./obamium.png");
    
    while (running) { 
        LAST = NOW;
        NOW = SDL_GetPerformanceCounter();

        deltaTime = float( NOW - LAST ) / 60.0f;

        sceCtrlReadBufferPositive(&pad, 1);
        if (pad.Buttons != 0) {
            if (pad.Buttons & PSP_CTRL_RIGHT) square.x += 20*deltaTime;
            else if (pad.Buttons & PSP_CTRL_LEFT) square.x -= 20*deltaTime;
        }

        // Clear the screen
        SDL_RenderClear(renderer);
        // Draw a red square
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        // SDL_RenderFillRect(renderer, &square);
        SDL_RenderCopy(renderer, texture, NULL, &square);

        // Draw everything on a white background
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderPresent(renderer);
    }

    return 0;
}
