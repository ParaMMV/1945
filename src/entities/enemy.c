#include "entities/enemy.h"

void initEnemy(Enemy *enemy)
{
     GameObjectInit(&enemy->base, (Vector2){400, 280}, (Vector2){50, 50}, (Texture2D){0});
    // base.isActive is now true, base.tint is WHITE

    enemy->base.position = (Vector2){960, 0};
    enemy->base.size = (Vector2){50, 50};
    enemy->speed = 30.f;
    enemy->shootingOffset =(Vector2){Vector2Scale(enemy->base.size, 0.3f).x,0};
    // for (int i = 0; i < MAX_BULLETS; i++)
    //     enemy->bullets[i] = createBullet(Vector2Add(enemy->position, enemy->shootingOffset));
    enemy->base.isActive=true;
    enemy->base.tint= RED;
}

// void shootBullet(Enemy *enemy)
// {
//     for (int i = 0; i < MAX_BULLETS; i++)
//     {
//         if (!enemy->bullets[i].isActive)
//         {
//             enemy->bullets[i].position = Vector2Add(enemy->position, enemy->shootingOffset);
//             enemy->bullets[i].isActive = true;
//             return;
//         }
//     }
// }

void UpdateEnemy(Enemy *enemy, float delta)
{
    enemy->base.position.y += enemy->speed * delta;
}

void DrawEnemy(Enemy *enemy)
{
    GameObjectDraw(&enemy->base);
}