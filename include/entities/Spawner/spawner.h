#ifndef SPAWNER_H
#define SPAWNER_H

#include "raylib/raylib.h"
#include "entities/base/GameObject.h"

// Asks a pool for one object at pos. Returns its GameObject, or NULL if the pool is full.
typedef GameObject *(*SpawnFn)(void *pool, Vector2 pos);

typedef struct Spawner
{
    void    *pool;         // borrowed, not owned
    SpawnFn  spawn;
    Vector2  objectSize;   // keeps the group on screen and starts it above the top
    float    timer;
    float    interval;     // seconds between spawns
    int      groupSize;    // 1 = single object, >1 = a row
    float    groupSpacing;
} Spawner;

void InitSpawner(Spawner *sp, void *pool, SpawnFn spawn, Vector2 objectSize,
                 float interval, int groupSize, float groupSpacing);
void UpdateSpawner(Spawner *sp, float delta);
void SpawnGroup(Spawner *sp);

#endif