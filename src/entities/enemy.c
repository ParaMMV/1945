#include "entities/enemy.h"
#include <stdio.h>

void InitEnemy(Enemy *enemy, const Atlas *atlas, Vector2 pos)
{
    GameObjectInit(&enemy->base, pos, ENEMY_SIZE);
    enemy->speed = ENEMY_SPEED;
    enemy->shootingOffset = (Vector2){Vector2Scale(enemy->base.size, ENEMY_SHOOTOFFSET_SCALE).x, 0};
    enemy->base.isActive = false;
    enemy->base.isSolid = true;
    enemy->direction = (Vector2){0, 1};
    enemy->bulletTimer = 0.0f;
    enemy->isDead = false;
    enemy->atlas = atlas;

    GameObjectSetSprite(&enemy->base, atlas, SPRITE_ENEMY);
    AnimatorSetRow(&enemy->anim, &enemy->base.source, ENEMY_ATLAS_SPACING, ENEMY_ANIMATION_FRAMES, ENEMY_ANIMATION_FPS, true);
}

void UpdateEnemy(Enemy *enemy, BulletPool *pool, float delta)
{
   
    if (enemy->isDead)   //if the enemy is dead, i only update the animator to make the explosion run its course
    {
        AnimatorUpdate(&enemy->anim, delta, &enemy->base.source);
        return;
    }

    enemy->base.position.y += enemy->direction.y * enemy->speed * delta;

    AnimatorUpdate(&enemy->anim, delta, &enemy->base.source);

    enemy->bulletTimer += delta;

   
    if (enemy->bulletTimer >= ENEMY_NXTSHOT_TIME)    //shoots when the timer reaches the desired value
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

    if (enemy->isDead)   //if the enemy is already dead/dying, skip
        return;

    //else, i turn the enemy into an explosion
    enemy->isDead = true;
    BecomeExplosion(&enemy->base, &enemy->anim, enemy->atlas);
}

void ShootEnemyBullet(Enemy *enemy, BulletPool *pool)
{
    GetBullet(pool, enemy->base.position, enemy->direction);
}