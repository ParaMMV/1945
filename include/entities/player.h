#ifndef PLAYER_H
#define PLAYER_H

#include "raylib/raylib.h"
#include "raylib/raymath.h"
#include "entities/base/GameObject.h"
#include "entities/bullet.h"
#include "entities/pools/bulletPool.h"
#include "game/GameConfig.h"
#include "helpers/Animator.h"
#include "helpers/SoundManager.h"
#include "entities/explosion.h"

#define PLAYER_SIZE ((Vector2){64, 64}) // on-screen size of the player

/// @brief player ship controlled with the keyboard
typedef struct Player
{
    GameObject base;        // base gameobject
    float speed;            // movement speed
    Vector2 direction;      // direction bullets travel in

    bool canShoot;          // true if the player is allowed to shoot
    float invulnTimer;      // time left of invulnerability
    Vector2 shootingOffset; // offset where bullets spawn
    Animator anim;          // sprite animation
    const Atlas *atlas;     // atlas used for sprites

    int health;             // current health
    int maxHealth;          // health after a respawn
    int lives;              // remaining lives
    bool isDead;            // true while the explosion plays
    int score;              // current score
} Player;

/// @brief initializes the player at the center of the screen
/// @param player player to initialize
/// @param atlas atlas used to set the sprite
void InitPlayer(Player *player, const Atlas *atlas);

/// @brief handles input, movement, shooting, respawn and animation
/// @param player player to update
/// @param pool bullet pool used to shoot
/// @param delta delta time
void UpdatePlayer(Player *player, BulletPool *pool, float delta);

/// @brief draws the player, blinking while invulnerable
/// @param player player to draw
void DrawPlayer(Player *player);

static void RespawnPlayer(Player *player);

/// @brief shoots a bullet from the player
/// @param player player that shoots
/// @param pool bullet pool the bullet is taken from
void ShootBullet(Player *player, BulletPool *pool);

/// @brief damages the player, ignored while dead or invulnerable
/// @param player player to damage
/// @param amount health to remove
void PlayerTakeDamage(Player *player, int amount);

#endif