#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <pspctrl.h>

#include "prefs.h"
#include "player.h"

using std::string;
using std::vector;

bool storeCollisionData = true;
bool playerIsNot = true;

vector<vector<float>> solidCells;
vector<int> winCell;
player player;

void draw_map(SDL_Renderer *renderer, SDL_Texture* spr_test_tile, SDL_Texture* spr_test_win_tile, vector<string> map) {
    SDL_Rect solidRect = {0,0,0,0};
    SDL_Rect winRect = {0,0,0,0};
    for (int y = 0; y < static_cast<int>(map.size()); ++y) {
        for (int x = 0; x < static_cast<int>(map.at(y).size()); ++x) {
            if (map.at(y).at(x) == '#') {
                solidRect = {
                    x*gridCell - player.position[0] + screenWidth/2 - player.playerRect.w/2,
                    y*gridCell - player.position[1] + screenHeight/2 - player.playerRect.h/2,
                    gridCell,
                    gridCell
                };
                SDL_RenderCopy(renderer, spr_test_tile, NULL, &solidRect);
            }
            if (map.at(y).at(x) == 'w') {
                winRect = {
                    x*gridCell - player.position[0] + screenWidth/2 - player.playerRect.w/2,
                    y*gridCell - player.position[1] + screenHeight/2 - player.playerRect.h/2,
                    gridCell,
                    gridCell
                };
                SDL_RenderCopy(renderer, spr_test_win_tile, NULL, &winRect);
            }
            if (map.at(y).at(x) == 'p' && playerIsNot) {
                player.position[0] = x*gridCell;
                player.position[1] = y*gridCell;
                playerIsNot = false;
            }
            if (map.at(y).at(x) == '#' && storeCollisionData) { solidCells.push_back({x*static_cast<int>(gridCell), y*static_cast<int>(gridCell)}); }
            if (map.at(y).at(x) == 'w' && storeCollisionData) { winCell = { x*static_cast<int>(gridCell), y*static_cast<int>(gridCell) }; }
        }
    }
    storeCollisionData = false;
}

int main(int argc, char *argv[]) {
    unsigned int NOW = SDL_GetPerformanceCounter();
    unsigned int LAST = 0;
    float deltaTime = 0;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER);
    SDL_Window * window = SDL_CreateWindow("window", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, screenWidth, screenHeight, 0);
    SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Rect square = {216, 96, 34, 64}; 
    SDL_Event event;
    
    SceCtrlData pad;
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    
    int running = 1;

    SDL_Texture* spr_test_tile = IMG_LoadTexture(renderer, "./assets/spr_test_tile.png");
    SDL_Texture* spr_test_player = IMG_LoadTexture(renderer, "./assets/spr_test_player.png");
    SDL_Texture* spr_test_win_tile = IMG_LoadTexture(renderer, "./assets/spr_test_win_tile.png");

    vector<float> mapSize { 0, 320, 0, 240 };
    vector<vector<string>> map {
            {
                "####################",
                "#                  #",
                "# ### # # ### #    #",
                "# # # # # # # #    #",
                "# ##  # # ### #    #",
                "# # # # # # # #    #",
                "# # #  #  # # ###  #",
                "#         p        #",
                "#                  #",
                "#  #     ##     #  #",
                "#  #     ##     #  #",
                "# ###   ####   ### #",
                "#                  #",
                "#         w        #",
                "####################"
            },
            {
                "####################",
                "#w                 #",
                "################## #",
                "                 # #",
                "################## #",
                "#                  #",
                "# ##################",
                "# #                 ",
                "# ##################",
                "#                  #",
                "################## #",
                "                 # #",
                "         ######### #",
                "         #p        #",
                "         ###########"
            },
            {
                "###########################################",
                "#p     #   #       #                      #",
                "#       # #        #                      #",
                "#        #         #                      #",
                "#                  #                     ##",
                "#        #         #                    # #",
                "#       # #        #  ###############  ####",
                "#      #   #                             w#",
                "#       # #        #  ###############  ####",
                "#        #         #                    # #",
                "#                  #                     ##",
                "#        #         #                      #",
                "#       # #        #                      #",
                "#      #   #       #                      #",
                "###########################################"
            },
            {
                "###",
                "#p#",
                "###"
            }
        };
    int currentMap = 0;
    while (running) {
        LAST = NOW;
        NOW = SDL_GetPerformanceCounter();

        deltaTime = float( NOW - LAST ) / 60.0f;
        SDL_RenderClear(renderer);
        draw_map(renderer, spr_test_tile, spr_test_win_tile, map[currentMap]);
        if (!playerIsNot) {
            if (static_cast<int>(player.position[0]) == winCell[0] && static_cast<int>(player.position[1]) == winCell[1]) {
                playerIsNot = 1;
                storeCollisionData = 1;
                solidCells = {};
                winCell = {-99,-99};
                currentMap++;
                continue;
            }
            sceCtrlReadBufferPositive(&pad, 1);
            player.draw(renderer, spr_test_player, solidCells, &pad);
        }
        
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderPresent(renderer);
    }
    return 0;
}