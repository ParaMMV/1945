#include "entities/enemy.h"
#include <stdio.h>

void InitEnemy(Enemy *enemy, const Atlas *atlas, Vector2 pos)
{
    GameObjectInit(&enemy->base, pos, (Vector2){31, 31});
    enemy->speed = 80.f;
    enemy->shootingOffset = (Vector2){Vector2Scale(enemy->base.size, 0.3f).x, 0};
    enemy->base.isActive = false;
    enemy->direction = (Vector2){0, 1};
    enemy->bulletTimer = 0.0f;
    enemy->isDead = false;
    enemy->atlas = atlas;

    GameObjectSetSprite(&enemy->base, atlas, SPRITE_ENEMY);
    AnimatorSetRow(&enemy->anim, &enemy->base.source, 2, 3, 16, true);
}

void UpdateEnemy(Enemy *enemy, BulletPool *pool, float delta)
{
    if (enemy->isDead)
    {
        AnimatorUpdate(&enemy->anim, delta, &enemy->base.source);
        return;
    }

    enemy->base.position.y += enemy->direction.y * enemy->speed * delta;

    AnimatorUpdate(&enemy->anim, delta, &enemy->base.source);

    enemy->bulletTimer += delta;

    if (enemy->bulletTimer >= 2)
    {
        PlaySfx(SFX_SHOT);
        ShootEnemyBullet(enemy, pool);
        enemy->bulletTimer = 0;
    }
}

void DrawEnemy(Enemy *enemy)
{
    GameObjectDraw(&enemy->base);
}

void EnemyDeath(Enemy *enemy)
{
    if (enemy->isDead)
        return;
    enemy->isDead = true;
    BecomeExplosion(&enemy->base, &enemy->anim, enemy->atlas);
}

void ShootEnemyBullet(Enemy *enemy, BulletPool *pool)
{
    GetBullet(pool, enemy->base.position, enemy->direction);
}