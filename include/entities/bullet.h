#ifndef BULLET_H
#define BULLET_H

#include "raylib/raylib.h"
#include "entities/base/GameObject.h"

typedef struct Bullet
{
    GameObject base;   // must stay first if you rely on casts
    float speed;
} Bullet;

void   initBullet(Bullet *bullet, Vector2 spawnPos);
Bullet createBullet(Vector2 spawnPos);
void   UpdateBullet(Bullet *bullet, float delta);
void   DrawBullet(Bullet *bullet);

#endif