#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib/raylib.h"
#include "entities/base/GameObject.h"
#include "game/GameConfig.h"
#include "helpers/collections/aiv_list.h"
#include <math.h>
#include <stdlib.h>


#define BACKGROUND_SCROLLSPEED 60.f
#define BACKGROUND_WATERTILE_SIZE (Vector2){30,30}

#define ISLAND_TYPES 3 // number of island sprites
#define ISLAND_SCALE 2.0f // scale of the sprite
#define ISLAND_SPEEDMULT 1.0f //decides how fast the island go
#define ISLAND_SPAWNINTERVAL 3.0f //interval at which islands spawn
#define ISLAND_TILES_SIZE (Vector2){63,63} //Size of the island Sprites


// Island source rectangles in the atlas (x, y, width, height).
static const Rectangle ISLAND_SOURCES[ISLAND_TYPES] = {
    {104, 500, 60, 64},
    {168, 500, 64, 64},
    {234, 500, 62, 64},
};

/// @brief scrolling background with randomly spawned islands
typedef struct Background
{

    const Atlas *atlas;       // atlas used for sprites

    Texture2D texture;        // texture of the atlas
    Rectangle tile;           // tile region inside the texture
    Vector2 tileSize;         // on-screen size of one tile
    float scrollSpeed;        // scroll speed in pixels per second
    float offset;             // current scroll offset, from 0 to tileSize.y

    // islands
    aiv_list_t islands;       // list of active islands
    float maxIslandHeight;    // height of the tallest island
    float islandScale;        // scale applied to islands
    float islandSpeedFactor;  // island speed relative to the scroll speed
    float spawnTimer;         // time since last island spawn
    float spawnInterval;      // seconds between island spawns
} Background;

/// @brief initializes the background
/// @param bg background to initialize
/// @param atlas atlas used to set the sprites
void InitBackground(Background *bg, const Atlas *atlas);

/// @brief scrolls the tiles and updates the islands
/// @param bg background to update
/// @param delta delta time
void UpdateBackground(Background *bg, float delta);

/// @brief draws the tiles and the islands
/// @param bg background to draw
void DrawBackground(const Background *bg);

/// @brief sets the island parameters
/// @param bg background to modify
/// @param scale scale applied to islands
/// @param speedFactor island speed relative to the scroll speed
/// @param spawnInterval seconds between island spawns
void SetIslands(Background *bg, float scale, float speedFactor, float spawnInterval);

/// @brief frees the island list
/// @param bg background to unload
void UnloadBackground(Background *bg);

#endif