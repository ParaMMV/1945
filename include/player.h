#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "raymath.h"
#include "GameObject.h"
#include "bullet.h"
#include "GameConfig.h"
#include "Animator.h"
#include "Atlas.h"

typedef struct Player
{
    GameObject base;          // position, size, texture, isActive... (must stay first)
    Animator anim;
    Vector2 shootingOffset;
    float speed;
    float velocity;
    bool canShoot;
    Bullet bullets[MAX_BULLETS];
    int health;
    float invulnTimer;
} Player;

void initPlayer(Player *player, Atlas *atlas);
void UpdatePlayer(Player *player, float delta);
void DrawPlayer(Player *player);
void shootBullet(Player *player);

#endif