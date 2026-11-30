#include "atlas.h"

void LoadAtlas(Atlas *atlas, const char *path)
{
    atlas->texture = LoadTexture(path);
    SetTextureFilter(atlas->texture, TEXTURE_FILTER_POINT);   // avoids blurry edges

    //border between frames is one pixel
    atlas->regions[SPRITE_PLAYER]            = (Rectangle){ 301,  103, 64, 64 };
    atlas->regions[SPRITE_PLAYER2]           = (Rectangle){ 301,  167, 64, 64 };
    atlas->regions[SPRITE_PLAYER3]           = (Rectangle){ 301,  322, 64, 64 };
    atlas->regions[SPRITE_BULLET]            = (Rectangle){  64,  0, 16, 16 };
    atlas->regions[SPRITE_ENEMY]             = (Rectangle){  80,  0, 48, 48 };
    atlas->regions[SPRITE_UPGRADE_HEALTH]    = (Rectangle){ 128,  0, 32, 32 };
    atlas->regions[SPRITE_UPGRADE_FIRE_RATE] = (Rectangle){ 160,  0, 32, 32 };
}

void UnloadAtlas(Atlas *atlas)
{
    UnloadTexture(atlas->texture);
}

Rectangle AtlasRegion(const Atlas *atlas, SpriteId id)
{
    return atlas->regions[id];
}

void GameObjectSetSprite(GameObject *go, const Atlas *atlas, SpriteId id)
{
    go->texture = atlas->texture;
    go->source  = atlas->regions[id];
}