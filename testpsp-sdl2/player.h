#pragma once

using std::string;
using std::vector;

class player {
    private:
        vector<float> previous_position = {0, 0};
        bool moving = false;
        int direction;
    public:
        vector<float> position = {0, 0};
        float speed = 1;
        SDL_Rect playerRect = {static_cast<int>(position[0]), static_cast<int>(position[1]), gridCell, gridCell};
        void draw(SDL_Renderer *renderer, SDL_Texture* spr_test_player, vector<vector<float>> solidCells, SceCtrlData *pad) {
            playerRect.x = playerRect.x - position[0] + screenWidth/2 - playerRect.w/2;
            playerRect.y = playerRect.y - position[1] + screenHeight/2 - playerRect.h/2;
            SDL_RenderCopy(renderer, spr_test_player, NULL, &playerRect);
            if (pad->Buttons != 0) {
                if ((pad->Buttons & PSP_CTRL_DOWN) && !moving) {
                    //previous_position = position;
                    if (std::find(solidCells.begin(), solidCells.end(), vector{position[0], position[1]+gridCell}) == solidCells.end()) {                    
                        moving = true;
                        direction = 0;
                    }
                } else if ((pad->Buttons & PSP_CTRL_UP) && !moving) {
                    //previous_position = position;
                    if (std::find(solidCells.begin(), solidCells.end(), vector{position[0], position[1]-gridCell}) == solidCells.end()) {
                        moving = true;
                        direction = 1;
                    }
                } else if ((pad->Buttons & PSP_CTRL_LEFT) && !moving) {
                    //previous_position = position;
                    if (std::find(solidCells.begin(), solidCells.end(), vector{position[0]-gridCell, position[1]}) == solidCells.end()) {
                        moving = true;
                        direction = 2;
                    }
                } else if ((pad->Buttons & PSP_CTRL_RIGHT) && !moving) {
                    //previous_position = position;
                    if (std::find(solidCells.begin(), solidCells.end(), vector{position[0]+gridCell, position[1]}) == solidCells.end()) {
                        moving = true;
                        direction = 3;
                    }
                }
            }
            if (moving && direction == 0) {
                position[1]+=speed;
                if (static_cast<int>(position[1]) % gridCell == 0) { moving = false; position[1] = floor(position[1]); }
            } else if (moving && direction == 1) {
                position[1]-=speed;
                if (static_cast<int>(position[1]) % gridCell == 0) { moving = false; position[1] = ceill(position[1]); }
            } else if (moving && direction == 2) {
                position[0]-=speed;
                if (static_cast<int>(position[0]) % gridCell == 0) { moving = false; position[0] = ceill(position[0]); }
            } else if (moving && direction == 3) {
                position[0]+=speed;
                if (static_cast<int>(position[0]) % gridCell == 0) { moving = false; position[0] = floor(position[0]); }
            }
            playerRect = {static_cast<int>(position[0]), static_cast<int>(position[1]), gridCell, gridCell};
            //In case you fuck something up
            //std::cout << static_cast<int>(position[0]) << ":" << static_cast<int>(position[1]) << "\n";
        };
};