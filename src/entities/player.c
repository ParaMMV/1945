#include "entities/player.h"

void initPlayer(Player *player, const Atlas *atlas)
{
    GameObjectInit(&player->base, (Vector2){SCREEN_WIDTH* 0.5f, SCREEN_HEIGHT * 0.5f}, PLAYER_SIZE);
    player->speed = 300.f;
    player->canShoot = true;
    player->invulnTimer = 0.f;
    player->direction = (Vector2){0, -1};
    player->maxHealth = 100;
    player->health = player->maxHealth;
    player->lives = 3;
    player->isDead= false;
    player->score = 0;
    player->atlas = atlas;

    GameObjectSetSprite(&player->base, atlas, SPRITE_PLAYER);

    player->shootingOffset = (Vector2){Vector2Scale(player->base.size, 0.25f).x, 0};

    AnimatorSetRow(&player->anim, &player->base.source, 2, 3, 16, true);
}

void shootBullet(Player *player, BulletPool *pool)
{
    PlaySfx(SFX_SHOT);
    Vector2 spawnPosition = Vector2Add(player->base.position, player->shootingOffset);
    GetBullet(pool, spawnPosition, player->direction);
}


void TakeDamage(Player *player, int amount)
{
    if (player->isDead || player->invulnTimer > 0.f) return;

    player->health -= amount;

    if (player->health > 0)
    {
        player->invulnTimer = 1.0f;          // survived: short grace period
        return;
    }

    player->health = 0;
    player->lives--;
    player->isDead = true;
    player->invulnTimer = 0.f;               // so the explosion isn't hidden by the blink
    BecomeExplosion(&player->base, &player->anim, player->atlas);
}

static void RespawnPlayer(Player *player)
{
    Vector2 c = GameObjectCenter(&player->base);
    player->base.size     = PLAYER_SIZE;
    player->base.position = (Vector2){ c.x - PLAYER_SIZE.x / 2, c.y - PLAYER_SIZE.y / 2 };
    player->base.rotation = 0.f;
    player->base.isSolid  = true;

    GameObjectSetSprite(&player->base, player->atlas, SPRITE_PLAYER);
    AnimatorSetRow(&player->anim, &player->base.source, 2, 3, 16, true);

    player->health = player->maxHealth;
    player->invulnTimer = 2.0f;
}

static void ClampToPlayfield(Player *p)
{
    GameObject *b = &p->base;
    b->position.x = Clamp(b->position.x, 0.f, SCREEN_WIDTH     - b->size.x);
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

    if (player->invulnTimer <= 0.f)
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
            shootBullet(player, pool);
    }

    ClampToPlayfield(player);

    if (player->invulnTimer > 0.f)
            player->invulnTimer -= delta;

    AnimatorUpdate(&player->anim, delta, &player->base.source);
}


void DrawPlayer(Player *player)
{

    //makes player bilnk when hit
    if (player->invulnTimer > 0.f && ((int)(player->invulnTimer * 10) % 2 == 0))

        return;

    GameObjectDraw(&player->base);
}