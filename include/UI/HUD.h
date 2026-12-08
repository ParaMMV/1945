#ifndef HUD_H
#define HUD_H

#include "raylib/raylib.h"
#include "entities/player.h"
#include "helpers/atlas.h"

#define HUD_HEIGHT 100

typedef struct Hud
{
    Texture2D texture;     // borrowed (the atlas), not owned
    Rectangle lifeIcon;    // source rect of the small plane in the atlas
} Hud;

void InitHud(Hud *hud, const Atlas *atlas);
void DrawHud(const Hud *hud, const Player *player);

#endif