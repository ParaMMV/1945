#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include "bullet.h"
#include "GameConfig.h"
#include "raymath.h"

#include "GameObject.h"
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