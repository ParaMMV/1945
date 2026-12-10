#include "entities/player.h"

void InitPlayer(Player *player, const Atlas *atlas)
{
    GameObjectInit(&player->base, (Vector2){SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f}, PLAYER_SIZE);
    player->speed = PLAYER_SPEED;
    player->canShoot = true;
    player->invulnTimer = 0.f;
    player->direction = (Vector2){0, -1};
    player->maxHealth = PLAYER_MAXHEALTH;
    player->health = player->maxHealth;
    player->lives = PLAYER_LIVES;
    player->isDead = false;
    player->base.isSolid=true;
    player->score = 0;
    player->atlas = atlas;

    GameObjectSetSprite(&player->base, atlas, SPRITE_PLAYER);

    player->shootingOffset = (Vector2){Vector2Scale(player->base.size, PLAYER_SHOOTOFFSET_SCALE).x, 0};

    AnimatorSetRow(&player->anim, &player->base.source, PLAYER_ATLAS_SPACING, PLAYER_ANIMATION_FRAMES, PLAYER_ANIMATION_FPS, true);
}

void ShootBullet(Player *player, BulletPool *pool)
{
    PlaySfx(SFX_SHOT);
    Vector2 spawnPosition = Vector2Add(player->base.position, player->shootingOffset);
    GetBullet(pool, spawnPosition, player->direction);
}

void PlayerTakeDamage(Player *player, int amount)
{
    if (player->isDead || player->invulnTimer > 0.f)
        return;

    player->health -= amount;

    if (player->health > 0)
    {
        player->invulnTimer = PLAYER_INVUL_LENGTH; //gives invicibility time to the player after respawning
        return;
    }

    player->health = 0;
    player->lives--;
    player->isDead = true;
    player->invulnTimer = 0.f; //hides the blink effect on the explosion
    BecomeExplosion(&player->base, &player->anim, player->atlas);
}

void RespawnPlayer(Player *player)
{
    Vector2 c = GameObjectCenter(&player->base);
    player->base.size = PLAYER_SIZE;
    player->base.position = (Vector2){c.x - PLAYER_SIZE.x / 2, c.y - PLAYER_SIZE.y / 2};
    player->base.isSolid = true;

    GameObjectSetSprite(&player->base, player->atlas, SPRITE_PLAYER);
    AnimatorSetRow(&player->anim, &player->base.source, PLAYER_ATLAS_SPACING, PLAYER_ANIMATION_FRAMES, PLAYER_ANIMATION_FPS, true);

    player->health = player->maxHealth;
    player->invulnTimer = 3.0f;
}

static void ClampToPlayfield(Player *p)
{
    GameObject *b = &p->base;
    b->position.x = Clamp(b->position.x, 0.f, SCREEN_WIDTH - b->size.x);
    b->position.y = Clamp(b->position.y, 0.f, PLAYFIELD_HEIGHT - b->size.y);
}

void UpdatePlayer(Player *player, BulletPool *pool, float delta)
{

    if (player->isDead)
    {
        AnimatorUpdate(&player->anim, delta, &player->base.source);
        if (player->anim.finished)
        {
            player->isDead = false;
            if (player->lives > 0)
                RespawnPlayer(player);
            else
                player->base.isActive = false; // game over
        }
        return;
    }

    if (player->invulnTimer <= 0.f) //the player can move ONLY if they haven't been hit recently
    {

        if (IsKeyDown(KEY_LEFT))
            player->base.position.x -= player->speed * delta;
        if (IsKeyDown(KEY_RIGHT))
            player->base.position.x += player->speed * delta;
        if (IsKeyDown(KEY_UP))
            player->base.position.y -= player->speed * delta;
        if (IsKeyDown(KEY_DOWN))
            player->base.position.y += player->speed * delta;

        if (IsKeyPressed(KEY_SPACE) && player->canShoot)
            ShootBullet(player, pool);
    }

    ClampToPlayfield(player);

    if (player->invulnTimer > 0.f)
        player->invulnTimer -= delta;

    AnimatorUpdate(&player->anim, delta, &player->base.source);
}

void DrawPlayer(Player *player)
{

        if (player->invulnTimer > 0.f && ((int)(player->invulnTimer * 10) % 2 == 0))// makes player bilnk when hit
        return;

    GameObjectDraw(&player->base);
}