#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib/raylib.h"

typedef struct Background
{
    Texture2D texture;   // borrowed handle (the atlas), not owned
    Rectangle tile;      // tile region inside the texture
    Vector2   tileSize;  // on-screen size of one tile
    float     scrollSpeed;   // pixels per second, downward
    float     offset;        // 0 .. tileSize.y
} Background;

void BackgroundInit(Background *bg, Texture2D texture, Rectangle tile,
                    Vector2 tileSize, float scrollSpeed);
void BackgroundUpdate(Background *bg, float delta);
void BackgroundDraw(const Background *bg, int screenWidth, int screenHeight);

#endif