#include "entities/bullet.h"

void initBullet(Bullet *bullet, Vector2 spawnPos)
{
     GameObjectInit(&bullet->base, spawnPos, (Vector2){20, 20}, (Texture2D){0});
    bullet->base.isActive = false;   // pooled bullets start inactive
    bullet->base.tint = YELLOW;      // used by the no-texture fallback
    bullet->speed = 750.f;
}

Bullet createBullet(Vector2 spawnPos)
{
    Bullet bullet = {0};
    initBullet(&bullet, spawnPos);
    return bullet;
}

void UpdateBullet(Bullet *bullet, float delta)
{
    bullet->base.position.y -= bullet->speed * delta;

    if (bullet->base.position.y + bullet->base.size.y < 0)
    bullet->base.isActive = false;
}

void DrawBullet(Bullet *bullet)
{
    GameObjectDraw(&bullet->base);
}