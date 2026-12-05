#include "game/Background.h"
#include <math.h>

void BackgroundInit(Background *bg, Texture2D texture, Rectangle tile,
                    Vector2 tileSize, float scrollSpeed)
{
    bg->texture = texture;
    bg->tile = tile;
    bg->tileSize = tileSize;
    bg->scrollSpeed = scrollSpeed;
    bg->offset = 0.f;
}

void BackgroundUpdate(Background *bg, float delta)
{
    bg->offset = fmodf(bg->offset + bg->scrollSpeed * delta, bg->tileSize.y);
}

void BackgroundDraw(const Background *bg, int screenWidth, int screenHeight)
{
    // start one tile above the screen so the scroll never shows a gap
    for (float y = bg->offset - bg->tileSize.y; y < screenHeight; y += bg->tileSize.y)
    {
        for (float x = 0; x < screenWidth; x += bg->tileSize.x)
        {
            Rectangle dst = { x, y, bg->tileSize.x, bg->tileSize.y };
            DrawTexturePro(bg->texture, bg->tile, dst, (Vector2){0, 0}, 0.f, WHITE);
        }
    }
}