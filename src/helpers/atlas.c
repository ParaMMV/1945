#include "helpers/atlas.h"

void LoadAtlas(Atlas *atlas, const char *path)
{
    atlas->texture = LoadTexture(path);

    //border between frames is one pixel
    atlas->regions[SPRITE_PLAYER]            = (Rectangle){ 4,  400, 64, 64 };
    atlas->regions[SPRITE_BULLET]            = (Rectangle){  268,  103, 31, 31 };
    
    atlas->regions[SPRITE_ENEMY]             = (Rectangle){  4, 466, 31, 31};
    atlas->regions[SPRITE_UPGRADE_HEALTH]    = (Rectangle){ 128,  0, 32, 32 };
    atlas->regions[SPRITE_UPGRADE_FIRE_RATE] = (Rectangle){ 160,  0, 32, 32 };
}

void UnloadAtlas(Atlas *atlas)
{
    UnloadTexture(atlas->texture);
}

void GameObjectSetSprite(GameObject *go, const Atlas *atlas, SpriteId id)
{
    go->texture = atlas->texture;
    go->source  = atlas->regions[id];
}