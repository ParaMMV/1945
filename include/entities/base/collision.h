#ifndef COLLISION_H
#define COLLISION_H

#include "entities/player.h"
#include "entities/pools/enemyPool.h"

/// @brief checks the collision for every entity in the game
/// @param player 
/// @param enemiesPool 
/// @param playerBulletPool 
/// @param enemyBulletPool 
void HandleCollisions(Player *player, EnemyPool *enemiesPool, BulletPool *playerBulletPool, BulletPool *enemyBulletPool);

#endif