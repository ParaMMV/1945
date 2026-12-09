
#include "entities/base/collision.h"

void HandleCollisions(Player *player, EnemyPool *enemiesPool, BulletPool *playerBulletPool, BulletPool *enemyBulletPool)
{
    // Player bullets vs enemies and enemy bullets
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *pb = &playerBulletPool->bullets[i];

        if (!pb->base.isActive)
            continue;

        // Player bullets vs enemies
        for (int e = 0; e < MAX_ENEMIES; e++)
        {
            if (!enemiesPool->enemies[e].base.isActive)
                continue;

            if (GameObjectsCollide(&pb->base, &enemiesPool->enemies[e].base))
            {
                player->score += 100;
                EnemyDeath(&enemiesPool->enemies[e]);
                ReleaseBullet(playerBulletPool, pb);
                break;
            }
        }

        if (!pb->base.isActive)
            continue;

        // Player bullets vs enemy bullets
        for (int b = 0; b < MAX_BULLETS; b++)
        {
            Bullet *eb = &enemyBulletPool->bullets[b];

            if (!eb->base.isActive)
                continue;

            if (GameObjectsCollide(&pb->base, &eb->base))
            {
                ReleaseBullet(playerBulletPool, pb);
                ReleaseBullet(enemyBulletPool, eb);
                break;
            }
        }
    }

    // Enemy bullets vs player
    for (int b = 0; b < MAX_BULLETS; b++)
    {
        Bullet *eb = &enemyBulletPool->bullets[b];

        if (!eb->base.isActive)
            continue;

        if (GameObjectsCollide(&eb->base, &player->base))
        {
            ReleaseBullet(enemyBulletPool, eb);
            PlayerTakeDamage(player, 10);
        }
    }

    // Enemies vs player
    for (int e = 0; e < MAX_ENEMIES; e++)
    {
        if (!enemiesPool->enemies[e].base.isActive)
            continue;

        if (GameObjectsCollide(&enemiesPool->enemies[e].base, &player->base))
        {
            PlayerTakeDamage(player, 50);
            EnemyDeath(&enemiesPool->enemies[e]);
        }
    }
}
