#include "entities/player.h"

void initPlayer(Player *player, Atlas *atlas)
{
    GameObjectInit(&player->base, (Vector2){SCREEN_WIDTH* 0.5f, SCREEN_HEIGHT * 0.5f}, (Vector2){64, 64});
    player->speed = 300.f;
    player->canShoot = true;
    player->health = 3;
    player->invulnTimer = 0.f;
    player->direction = (Vector2){0, -1};
    player->maxHealth = 100;
    player->health = player->maxHealth;
    player->lives = 3;
    player->score = 0;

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
     if (player->invulnTimer > 0.f) return;

    player->health -= amount;
    player->invulnTimer = 3.0f;

    if (player->health <= 0)
    {
        player->lives--;
        if (player->lives > 0)
        {
            player->health = player->maxHealth;   
            player->invulnTimer = 3.0f;           
        }
        else
        {
            player->health = 0;
        }
    }
}

static void ClampToPlayfield(Player *p)
{
    GameObject *b = &p->base;
    b->position.x = Clamp(b->position.x, 0.f, SCREEN_WIDTH     - b->size.x);
    b->position.y = Clamp(b->position.y, 0.f, PLAYFIELD_HEIGHT - b->size.y);
}

void UpdatePlayer(Player *player, BulletPool *pool, float delta)
{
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