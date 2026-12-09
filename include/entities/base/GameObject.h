#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "raylib/raylib.h"
#include "helpers/atlas.h"
#include <stdbool.h>

typedef struct GameObject
{
    // Transform
    Vector2 position; // top-left corner
    Vector2 size;     // on-screen size

    // Collision (offset and size relative to position)
    Vector2 hitboxOffset; //unused, assets were mostly centered
    Vector2 hitboxSize; // same here, mostly unused

    // Rendering
    Texture2D texture;
    Rectangle source;  // region of the texture;
    Color tint;

    // State
    bool isActive; 
    bool isSolid; //used to check wether the gameObject can collide or not
} GameObject;

/// @brief used to initialize the game object
/// @param go initialized game object
/// @param position position of the game object
/// @param size visual dimension of the game object
void GameObjectInit(GameObject *go, Vector2 position, Vector2 size);

/// @brief sets the sprite for the game object
/// @param go 
/// @param atlas pointer to the atlas
/// @param id id for the texture you want to apply to the gameObject
void GameObjectSetSprite(GameObject *go, const Atlas *atlas, SpriteId id);

/// @brief returns the rectangle of the gameobject
/// @param go 
/// @return 
Rectangle GameObjectRect(const GameObject *go);

/// @brief returns the gameobject's hitbox
/// @param go 
/// @return 
Rectangle GameObjectHitbox(const GameObject *go);
/// @brief returns the center of the gameobject
/// @param go 
/// @return 
Vector2 GameObjectCenter(const GameObject *go);
/// @brief check between two gameObjects to see if they collide
/// @param a 
/// @param b 
/// @return 
bool GameObjectsCollide(const GameObject *a, const GameObject *b);
/// @brief draw gameObject
/// @param go 
void GameObjectDraw(const GameObject *go);

#endif