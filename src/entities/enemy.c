#include "entities/enemy.h"

void initEnemy(Enemy *enemy, Atlas *atlas, Vector2 pos)
{
     GameObjectInit(&enemy->base, (Vector2){400, 280}, (Vector2){100, 100}, (Texture2D){0});

    enemy->base.position = pos;
    //enemy->base.position = (Vector2){960, 0};
    //enemy->base.size = (Vector2){50, 50};
    enemy->speed = 30.f;
    enemy->shootingOffset =(Vector2){Vector2Scale(enemy->base.size, 0.3f).x,0};
    // for (int i = 0; i < MAX_BULLETS; i++)
    //     enemy->bullets[i] = createBullet(Vector2Add(enemy->position, enemy->shootingOffset));
    enemy->base.isActive=true;

    GameObjectSetSprite(&enemy->base, atlas, SPRITE_ENEMY);
    AnimatorSetRow(&enemy->anim, &enemy->base.source,2, 3, 16, true);
}

void UpdateEnemy(Enemy *enemy, BulletPool *pool, float delta)
{
    enemy->base.position.y += enemy->speed * delta;

    AnimatorUpdate(&enemy->anim, delta,&enemy->base.source);
}

void DrawEnemy(Enemy *enemy)
{
    GameObjectDraw(&enemy->base);
}