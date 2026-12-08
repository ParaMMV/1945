
#include "entities/base/collision.h"
#include "entities/base/GameObject.h"
#include "game/GameConfig.h"

static void DamagePlayer(Player *player, int amount)
{
     if (player->invulnTimer > 0.f) return;

    player->health -= amount;
    player->invulnTimer = 1.0f;

    if (player->health <= 0)
    {
        player->lives--;
        if (player->lives > 0)
        {
            player->health = player->maxHealth;   
            player->invulnTimer = 2.0f;           
        }
        else
        {
            player->health = 0;
        }
    }
}

void HandleCollisions(Player *player, EnemyPool *enemiesPool, BulletPool *playerBulletPool, BulletPool *enemyBulletPool, Upgrade upgrades[], int upgradeCount)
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

            if (GameObjectsCollide(&pb->base,&enemiesPool->enemies[e].base))
            {
                player->score += 100;
                ReleaseBullet(playerBulletPool, pb);
                ReleaseEnemy(enemiesPool,&enemiesPool->enemies[e]);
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
            DamagePlayer(player, 10);
        }
    }

    // Enemies vs player
    for (int e = 0; e < MAX_ENEMIES; e++)
    {
        if (!enemiesPool->enemies[e].base.isActive)
            continue;

        if (GameObjectsCollide(&enemiesPool->enemies[e].base, &player->base))
        {
            DamagePlayer(player, 50);
        }
    }

    // Upgrades vs player
    for (int u = 0; u < upgradeCount; u++)
    {
        if (!upgrades[u].base.isActive)
            continue;

        if (GameObjectsCollide(&upgrades[u].base, &player->base))
        {
            upgrades[u].base.isActive = false;

            switch (upgrades[u].type)
            {
                case UPGRADE_HEALTH:
                    player->health++;
                    break;

                case UPGRADE_FIRE_RATE:
                    // Apply fire rate upgrade
                    break;
            }
        }
    }
}
