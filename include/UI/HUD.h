#ifndef HUD_H
#define HUD_H

#include "entities/player.h"
#include "helpers/atlas.h"

typedef struct Hud
{
    const Atlas *atlas;  
} Hud;

void InitHud(Hud *hud, const Atlas *atlas);
void DrawHud(const Hud *hud, const Player *player);

#endif