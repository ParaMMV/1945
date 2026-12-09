#ifndef ENEMY_POOL_H
#define ENEMY_POOL_H

#include "entities/enemy.h"
#include "helpers/collections/aiv_queue.h"
#include "game/GameConfig.h"

/// @brief fixed-size pool of enemies
typedef struct EnemyPool
{
    Enemy enemies[MAX_ENEMIES]; //enemies
    aiv_queue_t available;      // contains the available enemies
    const Atlas *atlas;         // pointer to the atlas
} EnemyPool;

/// @brief initializes the pool, deactivates every enemy and puts them all in the available queue
/// @param pool pool to initialize
/// @param atlas atlas used to set the enemy sprite
void InitEnemyPool(EnemyPool *pool, const Atlas *atlas);

/// @brief updates every active enemy 
/// @param pool pool to update
/// @param bulletPool
/// @param delta delta time
void UpdateEnemyPool(EnemyPool *pool, BulletPool *bulletPool, float delta);

/// @brief draws every active enemy
/// @param pool
void DrawEnemyPool(EnemyPool *pool);

/// @brief takes an enemy from the pool, re-initializes it and places it at the given position
/// @param pool
/// @param spawnPos spawn position
/// @return the activated enemy
Enemy *GetEnemy(EnemyPool *pool, Vector2 spawnPos);

/// @brief checks whether an enemy has left the play area
/// @param enemy 
/// @return true if the enemy is outside the play area
bool IsEnemyOutOfPlay(const Enemy *enemy);

/// @brief deactivates an enemy and returns it to the pool;
/// @param pool 
/// @param enemy 
void ReleaseEnemy(EnemyPool *pool, Enemy *enemy);

/// @brief frees the enemy pool
/// @param pool
void DestroyEnemyPool(EnemyPool *pool);

#endif