#ifndef ENEMY_H
#define ENEMY_H

#include "raylib/raylib.h"
#include "entities/bullet.h"
#include "game/GameConfig.h"
#include "raylib/raymath.h"
#include "entities/base/GameObject.h"
typedef struct Enemy
{
    GameObject base;
    float speed;
    int health;
    Vector2 shootingOffset;
} Enemy;

void initEnemy(Enemy *enemy);
void UpdateEnemy(Enemy *enemy, float delta);
void DrawEnemy(Enemy *enemy);
// void shootBullet(Enemy *enemy);
#endif