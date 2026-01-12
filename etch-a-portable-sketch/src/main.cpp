#include <SDL.h>
#include <SDL_image.h>
#include <screen.hpp>

int main(int argc, char *argv[]) {
    SketchScreen screen = SketchScreen();
    while (screen.refresh());
    return 0;
}

