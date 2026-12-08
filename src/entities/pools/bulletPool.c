#include "entities/pools/bulletPool.h"

void InitBulletPool(BulletPool *pool, Atlas *atlas)
{
    aiv_queue_init(&pool->available);

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        initBullet(&pool->bullets[i], (Vector2){0, 0}, atlas);

        aiv_queue_enqueue(
            &pool->available,
            &pool->bullets[i]
        );
    }
}

void UpdateBulletPool(BulletPool *pool, float delta)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *bullet = &pool->bullets[i];

        if (!bullet->base.isActive)
            continue;

        UpdateBullet(bullet, delta);

        if (bullet->base.position.y + bullet->base.size.y < 0 || bullet->base.position.y > SCREEN_HEIGHT ||
            bullet->base.position.x + bullet->base.size.x < 0 || bullet->base.position.x > SCREEN_WIDTH)
        ReleaseBullet(pool, bullet);
    }
}

void DrawBulletPool(BulletPool *pool)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *bullet = &pool->bullets[i];

        if (bullet->base.isActive)
            DrawBullet(bullet);
    }
}

Bullet *GetBullet(BulletPool *pool, Vector2 spawnPos, Vector2 direction)
{
    Bullet *bullet = aiv_queue_dequeue(&pool->available);

    if (bullet == NULL)
        return NULL;

    bullet->base.position = spawnPos;
    bullet->direction = direction;
    bullet->base.isActive = true;


    return bullet;
}

void ReleaseBullet(BulletPool *pool, Bullet *bullet)
{
    if (bullet == NULL || !bullet->base.isActive)
        return;

    bullet->base.isActive = false;

    aiv_queue_enqueue(&pool->available, bullet);
}

void DestroyBulletPool(BulletPool *pool)
{
    aiv_queue_destroy(&pool->available);
}