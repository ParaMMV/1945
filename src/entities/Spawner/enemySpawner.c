#include "entities/Spawner/enemySpawner.h"
#include "game/GameConfig.h"

void InitSpawner(Spawner *sp, EnemyPool *pool, Vector2 objectSize, float interval)
{
    sp->pool = pool;
    sp->objectSize = objectSize;
    sp->timer = 0.f;
    sp->interval = interval;
}

void SpawnObject(Spawner *sp)
{
    int maxX = SCREEN_WIDTH - (int)sp->objectSize.x;
    if (maxX < 0)
        maxX = 0;

    Vector2 pos = {(float)GetRandomValue(0, maxX),-sp->objectSize.y};

    GetEnemy(sp->pool, pos);
}

void UpdateSpawner(Spawner *sp, float delta)
{
    sp->timer += delta;
    if (sp->timer >= sp->interval)
    {
        sp->timer -= sp->interval;
        SpawnObject(sp);
    }
}