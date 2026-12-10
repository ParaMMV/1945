#ifndef HUD_H
#define HUD_H

#include "entities/player.h"
#include "helpers/atlas.h"


/// @brief user interface drawn over the game
typedef struct Hud
{
    const Atlas *atlas; // atlas used for sprites
} Hud;

/// @brief initializes the hud
/// @param hud hud to initialize
/// @param atlas atlas used to set the sprites
void InitHud(Hud *hud, const Atlas *atlas);

/// @brief draws the health, lives and score of the player
/// @param hud hud to draw
/// @param player player whose stats are shown
void DrawHud(const Hud *hud, const Player *player);

#endif