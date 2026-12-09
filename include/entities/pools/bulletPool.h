#ifndef BULLET_POOL_H
#define BULLET_POOL_H

#include "entities/bullet.h"
#include "helpers/collections/aiv_queue.h"
#include "game/GameConfig.h"

/// @brief fixed-size pool of bullets
typedef struct BulletPool
{
    Bullet bullets[MAX_BULLETS]; // bullets
    aiv_queue_t available;       // contains the available bullets
} BulletPool;

/// @brief initializes the pool, deactivates every bullet and puts them all in the available queue
/// @param pool pool to initialize;
/// @param atlas atlas used to set the bullet sprite;
void InitBulletPool(BulletPool *pool, const Atlas *atlas);

/// @brief takes a bullet from the pool, activates it and places it at the chosen position
/// @param pool 
/// @param spawnPos position of the bullet
/// @param direction direction the bullet travels in
/// @return the activated bullet, or NULL if every bullet is already in use
Bullet *GetBullet(BulletPool *pool, Vector2 spawnPos, Vector2 direction);

/// @brief deactivates a bullet and returns it to the pool;
/// @param pool 
/// @param bullet
void ReleaseBullet(BulletPool *pool, Bullet *bullet);

/// @brief moves every active bullet
/// @param pool 
/// @param delta delta time
void UpdateBulletPool(BulletPool *pool, float delta);

/// @brief checks whether a bullet has left the play area (the area visible to the player)
/// @param bullet
/// @return true if the bullet is outside the play area and can be released
bool IsBulletOutOfPlay(const Bullet *bullet);

/// @brief draws every active bullet in the pool
/// @param pool
void DrawBulletPool(BulletPool *pool);

/// @brief frees the Bullet Pool
/// @param pool
void DestroyBulletPool(BulletPool *pool);

#endif