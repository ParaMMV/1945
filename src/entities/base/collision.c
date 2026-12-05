#include "entities/base/collision.h"
#include "entities/base/GameObject.h"
#include "game/GameConfig.h"   // MAX_BULLETS

static void DamagePlayer(Player *player, int amount)
{
    if (player->invulnTimer > 0.f) return;   // still immune
    player->health -= amount;
    player->invulnTimer = 1.0f;              // 1 second of immunity
}

void HandleCollisions(Player *player,
                      Enemy enemies[], int enemyCount,
                      Bullet enemyBullets[], int enemyBulletCount,
                      Upgrade upgrades[], int upgradeCount)
{
    // Player bullets vs enemies, and player bullets vs enemy bullets
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *pb = &player->bullets[i];
        if (!pb->base.isActive) continue;

        for (int e = 0; e < enemyCount; e++)
        {
            if (GameObjectsCollide(&pb->base, &enemies[e].base))
            {
                pb->base.isActive = false;
                enemies[e].health--;
                if (enemies[e].health <= 0)
                    enemies[e].base.isActive = false;
                break;   // this bullet is spent
            }
        }
        if (!pb->base.isActive) continue;

        for (int b = 0; b < enemyBulletCount; b++)
        {
            if (GameObjectsCollide(&pb->base, &enemyBullets[b].base))
            {
                pb->base.isActive = false;
                enemyBullets[b].base.isActive = false;
                break;
            }
        }
    }

    // Enemy bullets vs enemies (friendly fire) and vs player
    for (int b = 0; b < enemyBulletCount; b++)
    {
        Bullet *eb = &enemyBullets[b];
        if (!eb->base.isActive) continue;

        for (int e = 0; e < enemyCount; e++)
        {
            if (GameObjectsCollide(&eb->base, &enemies[e].base))
            {
                eb->base.isActive = false;
                enemies[e].base.isActive = false;   // or damage it instead
                break;
            }
        }
        if (!eb->base.isActive) continue;

        if (GameObjectsCollide(&eb->base, &player->base))
        {
            eb->base.isActive = false;
            DamagePlayer(player, 1);
        }
    }

    // Enemies vs player
    for (int e = 0; e < enemyCount; e++)
    {
        if (GameObjectsCollide(&enemies[e].base, &player->base))
        {
            DamagePlayer(player, 1);
            // enemies[e].base.isActive = false;   // optional: enemy dies on impact
        }
    }

    // Upgrades vs player
    for (int u = 0; u < upgradeCount; u++)
    {
        if (GameObjectsCollide(&upgrades[u].base, &player->base))
        {
            upgrades[u].base.isActive = false;
            switch (upgrades[u].type)
            {
                case UPGRADE_HEALTH:    player->health++; break;
                case UPGRADE_FIRE_RATE: /* apply your effect */ break;
            }
        }
    }
}