#ifndef SPAWNER_H
#define SPAWNER_H

#include "raylib/raylib.h"
#include "entities/pools/enemyPool.h"

typedef struct Spawner
{
    EnemyPool *pool;    // borrowed, not owned
    Vector2 objectSize; // keeps the object on screen and starts it above the top
    float timer;
    float interval;     // seconds between spawns
} Spawner;

void InitSpawner(Spawner *sp, EnemyPool *pool, Vector2 objectSize, float interval);
void UpdateSpawner(Spawner *sp, float delta);
void SpawnObject(Spawner *sp);

#endif