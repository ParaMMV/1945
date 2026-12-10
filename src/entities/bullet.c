#include "entities/bullet.h"

void InitBullet(Bullet *bullet, Vector2 spawnPos, const Atlas *atlas)
{
    GameObjectInit(&bullet->base, spawnPos, BULLET_SIZE);
    bullet->base.isActive = false;
    bullet->base.isSolid = true;
    bullet->base.tint = YELLOW;
    bullet->speed = BULLET_SPEED;
    bullet->direction = (Vector2){0, -1};
    

    GameObjectSetSprite(&bullet->base, atlas, SPRITE_BULLET);
}

Bullet createBullet(Vector2 spawnPos, const Atlas *atlas)
{
    Bullet bullet = {0};
    InitBullet(&bullet, spawnPos, atlas);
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