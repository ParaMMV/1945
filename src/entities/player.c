#include "entities/player.h"

void initPlayer(Player *player, Atlas *atlas)
{
    GameObjectInit(&player->base, (Vector2){400, 280}, (Vector2){100, 100}, (Texture2D){0});
    player->speed = 300.f;
    player->canShoot = true;
    player->health = 3;
    player->invulnTimer = 0.f;
    player->direction = (Vector2){0,-1};
    player->maxHealth = 100;
    player->health    = player->maxHealth;
    player->lives     = 3;
    player->score     = 0;

    GameObjectSetSprite(&player->base, atlas, SPRITE_PLAYER);


    player->shootingOffset = (Vector2){ Vector2Scale(player->base.size, 0.35f).x, 0 };

    AnimatorSetRow(&player->anim, &player->base.source,2, 3, 16, true);
}

void shootBullet(Player *player, BulletPool *pool)
{
    Vector2 spawnPosition = Vector2Add(player->base.position,player->shootingOffset);
    GetBullet(pool, spawnPosition, player->direction);
}

void UpdatePlayer(Player *player, BulletPool *pool, float delta)
{
    if (IsKeyDown(KEY_LEFT))  player->base.position.x -= player->speed * delta;
    if (IsKeyDown(KEY_RIGHT)) player->base.position.x += player->speed * delta;
    if (IsKeyDown(KEY_UP))    player->base.position.y -= player->speed * delta;
    if (IsKeyDown(KEY_DOWN))  player->base.position.y += player->speed * delta;

    if (player->invulnTimer > 0.f)
        player->invulnTimer -= delta;

    if (IsKeyPressed(KEY_SPACE) && player->canShoot)
        shootBullet(player, pool);

    AnimatorUpdate(&player->anim, delta,&player->base.source);
}

void DrawPlayer(Player *player)
{
    if (player->invulnTimer > 0.f && ((int)(player->invulnTimer * 10) % 2 == 0))
    
        return;

    GameObjectDraw(&player->base);
}