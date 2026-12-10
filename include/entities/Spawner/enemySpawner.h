#ifndef SPAWNER_H
#define SPAWNER_H

#include "raylib/raylib.h"
#include "entities/pools/enemyPool.h"

/// @brief spawns enemies at random positions above the screen at a fixed interval
typedef struct Spawner
{
    EnemyPool *pool;    // pool enemies are taken from
    Vector2 objectSize; // size of the spawned object
    float timer;        // time since last spawn
    float interval;     // seconds between spawns
} Spawner;

/// @brief initializes the spawner
/// @param sp spawner to initialize
/// @param pool enemy pool to spawn from
/// @param objectSize size of the spawned object
/// @param interval seconds between spawns
void InitSpawner(Spawner *sp, EnemyPool *pool, Vector2 objectSize, float interval);

/// @brief advances the timer and spawns an enemy when the interval is reached
/// @param sp spawner to update
/// @param delta delta time
void UpdateSpawner(Spawner *sp, float delta);

/// @brief spawns one enemy at a random x position above the screen
/// @param sp spawner to use
void SpawnObject(Spawner *sp);

#endif