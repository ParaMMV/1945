#ifndef ATLAS_H
#define ATLAS_H

#include "raylib/raylib.h"

/// @brief ids of the sprites stored in the atlas
typedef enum SpriteId
{
    SPRITE_PLAYER,            
    SPRITE_BULLET,            
    SPRITE_ENEMY,             
    SPRITE_EXPLOSION,         

    SPRITE_WATER,            
    SPRITE_ISLAND_0,       
    SPRITE_ISLAND_1,          
    SPRITE_ISLAND_2,         

    SPRITE_LIFE_ICON,        
    SPRITE_GAME_LOGO,
    SPRITE_COUNT            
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