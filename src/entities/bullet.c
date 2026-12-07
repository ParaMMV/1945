#include "entities/bullet.h"

void initBullet(Bullet *bullet, Vector2 spawnPos, Atlas *atlas)
{
     GameObjectInit(&bullet->base, spawnPos, (Vector2){31, 31}, (Texture2D){0});
    bullet->base.isActive = false;   
    bullet->base.tint = YELLOW;     
    bullet->speed = 750.f;
    bullet->direction = (Vector2){0,-1};

    GameObjectSetSprite(&bullet->base, atlas, SPRITE_BULLET);
}

Bullet createBullet(Vector2 spawnPos, Atlas *atlas)
{
    Bullet bullet = {0};
    initBullet(&bullet, spawnPos, atlas);
    return bullet;
}

void UpdateBullet(Bullet *bullet, float delta)
{
    bullet->base.position.x += bullet->direction.x * bullet->speed * delta;
    bullet->base.position.y += bullet->direction.y * bullet->speed * delta;
}

void DrawBullet(Bullet *bullet)
{
    GameObjectDraw(&bullet->base);
}