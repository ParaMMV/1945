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

    atlas->regions[SPRITE_ISLAND_0]= (Rectangle){ 104, 500, 60, 64 };
    atlas->regions[SPRITE_ISLAND_1]= (Rectangle){ 168, 500, 64, 64 };
    atlas->regions[SPRITE_ISLAND_2]= (Rectangle){ 234, 500, 62, 64 };
}

void UnloadAtlas(Atlas *atlas)
{
    UnloadTexture(atlas->texture);
}

