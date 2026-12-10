#ifndef ENEMY_H
#define ENEMY_H

#include "raylib/raylib.h"
#include "entities/bullet.h"
#include "game/GameConfig.h"
#include "raylib/raymath.h"
#include "entities/pools/bulletPool.h"
#include "entities/base/GameObject.h"
#include "helpers/Animator.h"
#include "helpers/SoundManager.h"
#include "entities/explosion.h"

#define ENEMY_SIZE  (Vector2){31, 31} //Size of enemy Srite
#define ENEMY_SPEED 80.f   //Enemy movement speed

#define ENEMY_SHOOTOFFSET_SCALE 0.3f 
#define ENEMY_NXTSHOT_TIME 2    //Time until next shot

#define ENEMY_ATLAS_SPACING 2   //spacing used to skip the border inbetween the Atlas Frames
#define ENEMY_ANIMATION_FRAMES 3 //number of frames in the anim
#define ENEMY_ANIMATION_FPS 16  //anim speed

/// @brief enemy that moves down the screen and shoots
typedef struct Enemy
{
    GameObject base;       // base gameobject
    float speed;           // movement speed
    Vector2 direction;     // direction of travel

    Vector2 shootingOffset; // offset where bullets spawn
    const Atlas *atlas;     // atlas used for sprites
    Animator anim;          // sprite animation

    float bulletTimer;      // timer used to count when to shoot
    bool isDead;            // true while the explosion plays

} Enemy;

/// @brief initializes an enemy as active
/// @param enemy enemy to initialize
/// @param atlas atlas used to set the sprite
/// @param pos position of the enemy
void InitEnemy(Enemy *enemy, const Atlas *atlas, Vector2 pos);

/// @brief moves the enemy, plays its animation and shoots
/// @param enemy enemy to update
/// @param pool bullet pool used to shoot
/// @param delta delta time
void UpdateEnemy(Enemy *enemy, BulletPool *pool, float delta);

/// @brief draws the enemy
/// @param enemy enemy to draw
void DrawEnemy(Enemy *enemy);

/// @brief kills the enemy and starts its explosion
/// @param enemy enemy to kill
void EnemyDeath(Enemy *enemy);

/// @brief shoots a bullet from the enemy
/// @param enemy enemy that shoots
/// @param pool bullet pool the bullet is taken from
void ShootEnemyBullet(Enemy *enemy, BulletPool *pool);

#endif