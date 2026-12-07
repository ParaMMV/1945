#ifndef BULLET_H
#define BULLET_H

#include "raylib/raylib.h"
#include "entities/base/GameObject.h"
#include "helpers/atlas.h"
typedef struct Bullet
{
    GameObject base;   
    Vector2 direction;
    float speed;

} Bullet;

void initBullet(Bullet *bullet, Vector2 spawnPos, Atlas *atlas);
Bullet createBullet(Vector2 spawnPos, Atlas *atlas);
void   UpdateBullet(Bullet *bullet, float delta);
void   DrawBullet(Bullet *bullet);

#endif