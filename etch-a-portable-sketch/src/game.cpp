#include <game.hpp>
#include <cmath>
#include <vector>

namespace {
    SDL_Surface* pixels;
    SDL_Texture* sprite;
    SDL_Rect sprite_rect;

    SDL_Surface* overlayPixels;
    SDL_Texture* overlaySprite;
    SDL_Rect overlay_rect;

    SDL_Surface* bgPixels;
    SDL_Texture* bgSprite;
    SDL_Rect bg_rect;

    SDL_FPoint cursorPos;
    float counter = 0;
    int eraseProgress = 0;
    
    std::vector<SDL_Point> points;

    int get_axis(PspCtrlButtons a, PspCtrlButtons b, SketchScreen& t) {
        return (bool)(t.pad.Buttons & a) - (bool)(t.pad.Buttons & b);
    }
}

void SketchGame::on_init(SketchScreen& t) {
    points = std::vector<SDL_Point>();
    points.push_back(SDL_Point{ (int)cursorPos.x, (int)cursorPos.y });
    pixels = IMG_Load("cursor.png");
    sprite = SDL_CreateTextureFromSurface(t.renderer, pixels);
    SDL_FreeSurface(pixels);
    SDL_QueryTexture(sprite, NULL, NULL, &sprite_rect.w, &sprite_rect.h);

    overlayPixels = IMG_Load("overlay.png");
    overlaySprite = SDL_CreateTextureFromSurface(t.renderer, overlayPixels);
    SDL_FreeSurface(overlayPixels);
    SDL_QueryTexture(overlaySprite, NULL, NULL, &overlay_rect.w, &overlay_rect.h);

    bgPixels = IMG_Load("background.png");
    bgSprite = SDL_CreateTextureFromSurface(t.renderer, bgPixels);
    SDL_FreeSurface(bgPixels);
    SDL_QueryTexture(bgSprite, NULL, NULL, &bg_rect.w, &bg_rect.h);

    sprite_rect.x = 480/2.0 - sprite_rect.w/2.0;
    sprite_rect.y = 272/2.0 - sprite_rect.h/2.0;
    cursorPos = { (float)sprite_rect.x, (float)sprite_rect.y };
}

int SketchGame::input_update(SketchScreen& t) {
    counter++;
    cursorPos.x += get_axis(PSP_CTRL_RIGHT, PSP_CTRL_LEFT, t);
    cursorPos.y += get_axis(PSP_CTRL_CROSS, PSP_CTRL_TRIANGLE, t);
    if (cursorPos.x <= 28) cursorPos.x = 28;
    if (cursorPos.x >= 450) cursorPos.x = 450;
    if (cursorPos.y <= 26) cursorPos.y = 26;
    if (cursorPos.y >= 205) cursorPos.y = 205;
    if (t.pad.Buttons & PSP_CTRL_CROSS || t.pad.Buttons & PSP_CTRL_TRIANGLE || t.pad.Buttons & PSP_CTRL_LEFT || t.pad.Buttons & PSP_CTRL_RIGHT) {
        points.at(points.size()-1) = SDL_Point{ (int)cursorPos.x, (int)cursorPos.y };
        if ((int)counter % 4 == 0) 
            points.push_back(SDL_Point{ (int)cursorPos.x, (int)cursorPos.y });
    }
    if (t.pad.Ly > 180 && (eraseProgress == 0 || eraseProgress == 2)) eraseProgress++;
    if (t.pad.Ly < 80 && (eraseProgress == 1 || eraseProgress == 3)) eraseProgress++;
    if ((int)counter % 120 == 0) eraseProgress = 0;
    if (eraseProgress >= 4) {
        points.clear();
        points.push_back(SDL_Point{ (int)cursorPos.x, (int)cursorPos.y });
        eraseProgress = 0;
    }

    if (t.pad.Buttons & PSP_CTRL_START) return false;
    return true;
}

void SketchGame::draw_update(SketchScreen& t) {
    SDL_FPoint screenOffset = { (t.pad.Lx/128.0f)*3-3, (t.pad.Ly/128.0f)*3-3};
    if (t.pad.Lx < 190 && t.pad.Lx > 90) screenOffset.x = 0;
    if (t.pad.Ly < 190 && t.pad.Ly > 90) screenOffset.y = 0;
    sprite_rect.x = cursorPos.x + screenOffset.x - sprite_rect.w/2.0;
    sprite_rect.y = cursorPos.y + screenOffset.y - sprite_rect.h/2.0;
    overlay_rect.x = 0;
    overlay_rect.y = 0;
    overlay_rect.x = overlay_rect.x + screenOffset.x;
    overlay_rect.y = overlay_rect.y + screenOffset.y;
    SDL_RenderCopy(t.renderer, bgSprite, NULL, &bg_rect);
    SDL_RenderCopy(t.renderer, sprite, NULL, &sprite_rect);
    SDL_RenderCopy(t.renderer, overlaySprite, NULL, &overlay_rect);
    SDL_SetRenderDrawColor(t.renderer, 0, 0, 0, 255);
    std::vector<SDL_Point> tempPoints;
    for (const SDL_Point& x : points) {
        tempPoints.push_back(SDL_Point{x.x + (int)screenOffset.x, x.y + (int)screenOffset.y});
    }
    SDL_RenderDrawLines(t.renderer, tempPoints.data(), tempPoints.size());
}

