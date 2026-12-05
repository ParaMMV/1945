#ifndef COLLISION_H
#define COLLISION_H

#include "entities/player.h"
#include "entities/bullet.h"
#include "entities/enemy.h"
#include "entities/upgrade.h"

void HandleCollisions(Player *player,
                      Enemy enemies[], int enemyCount,
                      Bullet enemyBullets[], int enemyBulletCount,
                      Upgrade upgrades[], int upgradeCount);

#endif