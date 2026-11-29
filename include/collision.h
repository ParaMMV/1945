#ifndef COLLISION_H
#define COLLISION_H

#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include "upgrade.h"

void HandleCollisions(Player *player,
                      Enemy enemies[], int enemyCount,
                      Bullet enemyBullets[], int enemyBulletCount,
                      Upgrade upgrades[], int upgradeCount);

#endif