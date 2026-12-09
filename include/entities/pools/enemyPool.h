#ifndef ENEMY_POOL_H
#define ENEMY_POOL_H

#include "entities/enemy.h"
#include "helpers/collections/aiv_queue.h"
#include "game/GameConfig.h"

typedef struct EnemyPool
{
    Enemy enemies[MAX_ENEMIES];
    aiv_queue_t available;
    const Atlas *atlas;
} EnemyPool;

void InitEnemyPool(EnemyPool *pool, const Atlas *atlas);
void UpdateEnemyPool(EnemyPool *pool, BulletPool *bulletPool,float delta);
void DrawEnemyPool(EnemyPool *pool);
Enemy *GetEnemy(EnemyPool *pool, Vector2 spawnPos);
GameObject *SpawnEnemyFn(void *pool, Vector2 pos);
void ReleaseEnemy(EnemyPool *pool, Enemy *enemy);
void DestroyEnemyPool(EnemyPool *pool);

#endif