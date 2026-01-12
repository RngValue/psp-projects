#pragma once
#include <pspctrl.h>
#include <SDL.h>
#include <SDL_image.h>

class SketchScreen {
public:
    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Event event;
    SceCtrlData pad;
    
    SketchScreen();
    ~SketchScreen();
    int refresh();
};
