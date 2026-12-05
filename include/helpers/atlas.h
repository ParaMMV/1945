#ifndef ATLAS_H
#define ATLAS_H

#include "raylib/raylib.h"
#include "entities/base/GameObject.h"

typedef enum SpriteId
{
    SPRITE_PLAYER,
    SPRITE_PLAYER2,
    SPRITE_PLAYER3,
    SPRITE_BULLET,
    SPRITE_ENEMY,
    SPRITE_UPGRADE_HEALTH,
    SPRITE_UPGRADE_FIRE_RATE,
    SPRITE_COUNT
} SpriteId;

typedef struct Atlas
{
    Texture2D texture;
    Rectangle regions[SPRITE_COUNT];
} Atlas;

void      LoadAtlas(Atlas *atlas, const char *path);
void      UnloadAtlas(Atlas *atlas);
Rectangle AtlasRegion(const Atlas *atlas, SpriteId id);

// Points a GameObject at a sprite in the atlas
void GameObjectSetSprite(GameObject *go, const Atlas *atlas, SpriteId id);

#endif