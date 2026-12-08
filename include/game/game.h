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
#include "entities/Spawner/spawner.h"
#include "UI/HUD.h"
#include "helpers/SoundManager.h"

typedef enum { STATE_PLAYING, STATE_GAME_OVER } GameState;

typedef struct Game
{
    GameState state;

    Atlas atlas;

    Player player;

    Enemy enemies[10];
    Upgrade upgrades[10];
    Bullet enemyBullets[10];

    BulletPool enemyBulletPool;
    BulletPool playerBulletPool;
    Spawner enemySpawner;
    EnemyPool enemyPool;
    Background background;

    Hud hud;
    


} Game;

static void StartRun(Game *game);
void InitGame(Game *game);
void UpdateGame(Game *game, float delta);
static void UpdatePlaying(Game *game, float delta);
void DrawGame(Game *game);
void UnloadGame(Game *game);

#endif