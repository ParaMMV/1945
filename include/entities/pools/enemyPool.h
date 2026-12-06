#ifndef ENEMY_POOL_H
#define ENEMY_POOL_H

#include "entities/enemy.h"
#include "helpers/collections/aiv_queue.h"
#include "game/GameConfig.h"

typedef struct EnemyPool
{
    Enemy enemies[MAX_ENEMIES];
    aiv_queue_t available;
} EnemyPool;

void InitEnemyPool(EnemyPool *pool, Atlas *atlas);
Enemy *GetEnemy(EnemyPool *pool, Vector2 spawnPos);
void ReleaseEnemy(EnemyPool *pool, Enemy *enemy);
void DestroyEnemyPool(EnemyPool *pool);

#endif