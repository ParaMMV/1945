#include "entities/pools/enemyPool.h"

void InitEnemyPool(EnemyPool *pool, Atlas *atlas)
{
    aiv_queue_init(&pool->available);

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        
    int maxX = SCREEN_WIDTH - 31;            //temporaneo!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    if (maxX < 0) maxX = 0;
    Vector2 pos = { (float)GetRandomValue(0, maxX), -31 };

        initEnemy(&pool->enemies[i], atlas,pos);

        pool->enemies[i].base.isActive = false;

        aiv_queue_enqueue(
            &pool->available,
            &pool->enemies[i]
        );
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