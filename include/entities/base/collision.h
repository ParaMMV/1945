#ifndef COLLISION_H
#define COLLISION_H

#include "entities/player.h"
#include "entities/bullet.h"
#include "entities/enemy.h"
#include "entities/upgrade.h"
#include "entities/pools/enemyPool.h"

void HandleCollisions(Player *player, EnemyPool *enemiesPool, BulletPool *playerBulletPool, BulletPool *enemyBulletPool, Upgrade upgrades[], int upgradeCount);
static void DamagePlayer(Player *player, int amount);

#endif