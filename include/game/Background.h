#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib/raylib.h"
#include "entities/base/GameObject.h"
#include "game/GameConfig.h"
#include "helpers/collections/aiv_list.h"

#define ISLAND_TYPES 3

// Island source rectangles in the atlas (x, y, width, height).
static const Rectangle ISLAND_SOURCES[ISLAND_TYPES] = {
    { 104, 500, 60, 64 },
    { 168, 500, 64, 64 },
    { 234, 500, 62, 64 },
};

typedef struct Background
{
    Texture2D texture;   // borrowed handle (the atlas), not owned
    Rectangle tile;      // tile region inside the texture
    Vector2   tileSize;  // on-screen size of one tile
    float     scrollSpeed;   // pixels per second, downward
    float     offset;        // 0 .. tileSize.y

    // islands
    aiv_list_t islands; 
    float maxIslandHeight;
    float      islandScale;
    float      islandSpeedFactor; 
    float      spawnTimer;
    float      spawnInterval;
} Background;

void InitBackground(Background *bg, Texture2D texture, Rectangle tile,
                    Vector2 tileSize, float scrollSpeed);
void UpdateBackground(Background *bg, float delta, int screenWidth, int screenHeight);
void DrawBackground(const Background *bg, int screenWidth, int screenHeight);
void SetIslands(Background *bg, float scale, float speedFactor, float spawnInterval);
void UnloadBackground(Background *bg);

#endif