#include "entities/Spawner/spawner.h"   // adjust the path
#include "game/GameConfig.h"

void InitSpawner(Spawner *sp, void *pool, SpawnFn spawn, Vector2 objectSize,
                 float interval, int groupSize, float groupSpacing)
{
    sp->pool = pool;
    sp->spawn = spawn;
    sp->objectSize = objectSize;
    sp->timer = 0.f;
    sp->interval = interval;
    sp->groupSize = groupSize;
    sp->groupSpacing = groupSpacing;
}

void SpawnGroup(Spawner *sp)
{
    float rowWidth = sp->groupSize * sp->objectSize.x
                   + (sp->groupSize - 1) * sp->groupSpacing;

    int maxX = SCREEN_WIDTH - (int)rowWidth;
    if (maxX < 0) maxX = 0;
    float startX = (float)GetRandomValue(0, maxX);

    for (int i = 0; i < sp->groupSize; i++)
    {
        Vector2 pos = { startX + i * (sp->objectSize.x + sp->groupSpacing),
                        -sp->objectSize.y };               // just above the screen
        if (!sp->spawn(sp->pool, pos)) break;              // pool full
    }
}

void UpdateSpawner(Spawner *sp, float delta)
{
    sp->timer += delta;
    if (sp->timer >= sp->interval)
    {
        sp->timer -= sp->interval;
        SpawnGroup(sp);
    }
}