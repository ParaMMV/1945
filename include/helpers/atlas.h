#ifndef ATLAS_H
#define ATLAS_H

#include "raylib/raylib.h"

typedef enum SpriteId
{
    SPRITE_PLAYER,
    SPRITE_BULLET,
    SPRITE_ENEMY,
    SPRITE_UPGRADE_HEALTH,
    SPRITE_UPGRADE_FIRE_RATE,
    SPRITE_EXPLOSION,

    SPRITE_ISLAND_0,
    SPRITE_ISLAND_1,
    SPRITE_ISLAND_2,

    SPRITE_LIFE_ICON,
    SPRITE_GAME_LOGO,
    SPRITE_COUNT
} SpriteId;

typedef struct Atlas
{
    Texture2D texture;
    Rectangle regions[SPRITE_COUNT];
} Atlas;

void      LoadAtlas(Atlas *atlas, const char *path);
void      UnloadAtlas(Atlas *atlas);

// Points a GameObject at a sprite in the atlas
//void GameObjectSetSprite(GameObject *go, const Atlas *atlas, SpriteId id);

#endif