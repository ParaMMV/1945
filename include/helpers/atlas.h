#ifndef ATLAS_H
#define ATLAS_H

#include "raylib/raylib.h"

/// @brief ids of the sprites stored in the atlas
typedef enum SpriteId
{
    SPRITE_PLAYER,            // player ship
    SPRITE_BULLET,            // bullet
    SPRITE_ENEMY,             // enemy ship
    SPRITE_UPGRADE_HEALTH,    // health upgrade
    SPRITE_UPGRADE_FIRE_RATE, // fire rate upgrade
    SPRITE_EXPLOSION,         // first frame of the explosion

    SPRITE_WATER,             // water tile
    SPRITE_ISLAND_0,          // island variant 0
    SPRITE_ISLAND_1,          // island variant 1
    SPRITE_ISLAND_2,          // island variant 2

    SPRITE_LIFE_ICON,         // life icon in the HUD
    SPRITE_GAME_LOGO,         // game logo
    SPRITE_COUNT              // number of sprites, keep last
} SpriteId;

/// @brief texture and the regions of each sprite inside it
typedef struct Atlas
{
    Texture2D texture;                // atlas texture
    Rectangle regions[SPRITE_COUNT];  // source rectangle of each sprite
} Atlas;

/// @brief loads the texture and sets the sprite regions
/// @param atlas atlas to load
/// @param path path of the atlas image
void LoadAtlas(Atlas *atlas, const char *path);

/// @brief unloads the texture
/// @param atlas atlas to unload
void UnloadAtlas(Atlas *atlas);

#endif