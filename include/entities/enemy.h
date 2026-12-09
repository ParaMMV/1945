#ifndef ENEMY_H
#define ENEMY_H

#include "raylib/raylib.h"
#include "entities/bullet.h"
#include "game/GameConfig.h"
#include "raylib/raymath.h"
#include "entities/bullet.h"
#include "entities/pools/bulletPool.h"
#include "entities/base/GameObject.h"
#include "helpers/Animator.h"
#include "helpers/SoundManager.h"
#include "entities/explosion.h"

typedef struct Enemy
{
    GameObject base;
    float speed;
    Vector2 direction;

    Vector2 shootingOffset;
    const Atlas *atlas;
    Animator anim;

    float bulletTimer;
    bool isDead;
    
} Enemy;

void initEnemy(Enemy *enemy, const Atlas *atlas, Vector2 pos);
void UpdateEnemy(Enemy *enemy, BulletPool* pool, float delta);
void DrawEnemy(Enemy *enemy);
void EnemyDeath(Enemy *enemy);
void shootEnemyBullet(Enemy *enemy, BulletPool *pool);
#endif