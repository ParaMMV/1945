#include "entities/pools/enemyPool.h"

void InitEnemyPool(EnemyPool *pool, Atlas *atlas)
{
    aiv_queue_init(&pool->available);

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        initEnemy(&pool->enemies[i], atlas,(Vector2){0,0});

        pool->enemies[i].base.isActive = false;

        aiv_queue_enqueue(
            &pool->available,
            &pool->enemies[i]
        );
    }
}

void UpdateEnemyPool(EnemyPool *pool, BulletPool *bulletPool,float delta)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *enemy = &pool->enemies[i];

        if (!enemy->base.isActive)
            continue;

        UpdateEnemy(enemy, bulletPool,delta);

        if (enemy->base.position.y + enemy->base.size.y < 0 || enemy->base.position.y > SCREEN_HEIGHT ||
            enemy->base.position.x + enemy->base.size.x < 0 || enemy->base.position.x > SCREEN_WIDTH)
        ReleaseEnemy(pool, enemy);

        if (!enemy->base.isActive)
            ReleaseEnemy(pool, enemy);
    }
    
}

void DrawEnemyPool(EnemyPool *pool)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *enemy = &pool->enemies[i];

        if (enemy->base.isActive)
            DrawEnemy(enemy);
    }
}

Enemy *GetEnemy(EnemyPool *pool, Vector2 spawnPos)
{
    Enemy *enemy = aiv_queue_dequeue(&pool->available);

    if (enemy == NULL)
        return NULL;

    enemy->base.position = spawnPos;
    enemy->base.isActive = true;

    return enemy;
}

GameObject *SpawnEnemyFn(void *pool, Vector2 pos)
{
    Enemy *e = GetEnemy((EnemyPool *)pool, pos);
    return e ? &e->base : NULL;
}

void ReleaseEnemy(EnemyPool *pool, Enemy *enemy)
{
    if (enemy == NULL || !enemy->base.isActive)
        return;

    enemy->base.isActive = false;

    aiv_queue_enqueue(&pool->available, enemy);
}

void DestroyEnemyPool(EnemyPool *pool)
{
    aiv_queue_destroy(&pool->available);
}