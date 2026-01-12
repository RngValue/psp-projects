#include <pspctrl.h>
#include <pspuser.h>
#include <screen.hpp>
#include <game.hpp>

namespace {
    int exit_callback(int arg1, int arg2, void *common) {
        sceKernelExitGame();
        return 0;
    }

    int callback_thread(SceSize args, void *argp) {
        int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
        sceKernelRegisterExitCallback(cbid);
        sceKernelSleepThreadCB();
        return 0;
    }

    int setup_callbacks(void) {
        int thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
        if(thid >= 0)
            sceKernelStartThread(thid, 0, 0);
        return thid;
    }
}

SketchScreen::SketchScreen() {
    setup_callbacks();
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER);
    IMG_Init(IMG_INIT_PNG);

    window = SDL_CreateWindow(
        "EtchASketch",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        480,
        272,
        0
    );

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SketchGame::on_init(*this);
}

SketchScreen::~SketchScreen() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int SketchScreen::refresh() {
    int running = true;
    sceCtrlReadBufferPositive(&pad, 1);
    running = SketchGame::input_update(*this);

    SDL_RenderClear(renderer);
    SketchGame::draw_update(*this);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderPresent(renderer);
    return running;
}
