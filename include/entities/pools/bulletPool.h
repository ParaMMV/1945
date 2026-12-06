#ifndef BULLET_POOL_H
#define BULLET_POOL_H

#include "entities/bullet.h"
#include "helpers/collections/aiv_queue.h"
#include "game/GameConfig.h"

typedef struct BulletPool
{
    Bullet bullets[MAX_BULLETS];
    aiv_queue_t available;
} BulletPool;

void InitBulletPool(BulletPool *pool);

Bullet *GetBullet(BulletPool *pool, Vector2 spawnPos);

void ReleaseBullet(BulletPool *pool, Bullet *bullet);

void UpdateBulletPool(BulletPool *pool, float delta);

void DrawBulletPool(BulletPool *pool);

void DestroyBulletPool(BulletPool *pool);

#endif