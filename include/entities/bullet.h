#ifndef BULLET_H
#define BULLET_H

#include "raylib/raylib.h"
#include "entities/base/GameObject.h"

#define BULLET_SIZE (Vector2){31,31}    //size of the bullet
#define BULLET_SPEED 750.f  //speed of the bullet

/// @brief projectile that travels in a straight line
typedef struct Bullet
{
    GameObject base;   // base gameobject
    Vector2 direction; // direction of travel
    float speed;       // movement speed

} Bullet;

/// @brief initializes a bullet as inactive
/// @param bullet bullet to initialize
/// @param spawnPos position of the bullet
/// @param atlas atlas used to set the sprite
void InitBullet(Bullet *bullet, Vector2 spawnPos, const Atlas *atlas);

/// @brief creates a bullet and returns it
/// @param spawnPos position of the bullet
/// @param atlas atlas used to set the sprite
/// @return the created bullet
Bullet createBullet(Vector2 spawnPos, const Atlas *atlas);

/// @brief moves the bullet
/// @param bullet bullet to update
/// @param delta delta time
void UpdateBullet(Bullet *bullet, float delta);

/// @brief draws the bullet
/// @param bullet bullet to draw
void DrawBullet(Bullet *bullet);

#endif