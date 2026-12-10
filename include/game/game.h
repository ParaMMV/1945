#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "raylib/raylib.h"
#include "entities/player.h"
#include "game/GameConfig.h"
#include "entities/enemy.h"
#include "entities/base/collision.h"
#include "entities/pools/bulletPool.h"
#include "entities/pools/enemyPool.h"
#include "helpers/atlas.h"
#include "game/Background.h"
#include "entities/Spawner/enemySpawner.h"
#include "UI/HUD.h"

/// @brief states of the game
typedef enum
{
    STATE_PLAYING,   // run in progress
    STATE_GAME_OVER  // waiting for ENTER to restart
} GameState;

/// @brief holds everything the game needs
typedef struct Game
{
    GameState state;               // current state

    Atlas atlas;                   // texture atlas

    Player player;                 // the player

    BulletPool enemyBulletPool;    // bullets shot by enemies
    BulletPool playerBulletPool;   // bullets shot by the player
    Spawner enemySpawner;          // spawns enemies
    EnemyPool enemyPool;           // all enemies
    Background background;         // scrolling background

    Hud hud;                       // user interface

} Game;

static void StartRun(Game *game);

/// @brief initializes the game, call once after InitWindow
/// @param game game to initialize
void InitGame(Game *game);

/// @brief updates the game based on its state
/// @param game game to update
/// @param delta delta time
void UpdateGame(Game *game, float delta);

static void UpdatePlaying(Game *game, float delta);

/// @brief draws the game
/// @param game game to draw
void DrawGame(Game *game);

/// @brief frees everything the game owns
/// @param game game to unload
void UnloadGame(Game *game);

#endif