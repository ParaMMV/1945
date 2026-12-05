#include "entities/player.h"

void initPlayer(Player *player, Atlas *atlas)
{
    GameObjectInit(&player->base, (Vector2){400, 280}, (Vector2){100, 100}, (Texture2D){0});
    player->speed = 300.f;
    player->velocity = 0;
    player->canShoot = true;
    player->health = 3;
    player->invulnTimer = 0.f;

    GameObjectSetSprite(&player->base, atlas, SPRITE_PLAYER);


    player->shootingOffset = (Vector2){ Vector2Scale(player->base.size, 0.3f).x, 0 };

    for (int i = 0; i < MAX_BULLETS; i++)
        player->bullets[i] = createBullet(Vector2Add(player->base.position, player->shootingOffset));

    AnimatorSetRow(&player->anim, &player->base.source,2, 3, 16, true);
    //AnimatorSetRow(&player->anim, 4,  4, 32, 32,1, 8, 1, true);
}

void shootBullet(Player *player)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!player->bullets[i].base.isActive)
        {
            player->bullets[i].base.position = Vector2Add(player->base.position, player->shootingOffset);
            player->bullets[i].base.isActive = true;
            return;
        }
    }
}

void UpdatePlayer(Player *player, float delta)
{
    if (IsKeyDown(KEY_LEFT))  player->base.position.x -= player->speed * delta;
    if (IsKeyDown(KEY_RIGHT)) player->base.position.x += player->speed * delta;
    if (IsKeyDown(KEY_UP))    player->base.position.y -= player->speed * delta;
    if (IsKeyDown(KEY_DOWN))  player->base.position.y += player->speed * delta;

    if (player->invulnTimer > 0.f)
        player->invulnTimer -= delta;

    if (IsKeyPressed(KEY_SPACE) && player->canShoot)
        shootBullet(player);

    AnimatorUpdate(&player->anim, delta,&player->base.source);
}

void DrawPlayer(Player *player)
{
    if (player->invulnTimer > 0.f && ((int)(player->invulnTimer * 10) % 2 == 0))
        return;

    GameObjectDraw(&player->base);
}