#ifndef PLAYER_H
#define PLAYER_H

#include "raylib/raylib.h"
#include "raylib/raymath.h"
#include "entities/base/GameObject.h"
#include "entities/bullet.h"
#include "entities/pools/bulletPool.h"
#include "game/GameConfig.h"
#include "helpers/Animator.h"
#include "helpers/SoundManager.h"

typedef struct Player
{
    GameObject base;
    float speed;
    Vector2 direction;

    bool canShoot;
    float invulnTimer;
    Vector2 shootingOffset;
    Animator anim;

    int health;
    int maxHealth;
    int lives;
    int score;
} Player;

void initPlayer(Player *player, Atlas *atlas);
void UpdatePlayer(Player *player, BulletPool *pool, float delta);
void DrawPlayer(Player *player);
void shootBullet(Player *player, BulletPool *pool);
void TakeDamage(Player *player, int amount);

#endif