#include "entities/pools/enemyPool.h"

void InitEnemyPool(EnemyPool *pool, const Atlas *atlas)
{
    pool->atlas=atlas;
    aiv_queue_init(&pool->available);

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        initEnemy(&pool->enemies[i], atlas, (Vector2){0, 0});
        pool->enemies[i].base.isActive = false;
        aiv_queue_enqueue(&pool->available, &pool->enemies[i]);
    }
}

static bool IsOutOfPlay(const Enemy *enemy)
{
    const float margin = 200.f;   
    return enemy->base.position.y > SCREEN_HEIGHT ||
           enemy->base.position.x + enemy->base.size.x < -margin ||
           enemy->base.position.x > SCREEN_WIDTH + margin;
}

void UpdateEnemyPool(EnemyPool *pool, BulletPool *bulletPool, float delta)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *enemy = &pool->enemies[i];
        if (!enemy->base.isActive) continue;

        UpdateEnemy(enemy, bulletPool, delta);

        if (enemy->isDead)
        {
            if (enemy->anim.finished)
                ReleaseEnemy(pool, enemy);       
        }
        else if (IsOutOfPlay(enemy))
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

    initEnemy(enemy, pool->atlas, spawnPos);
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