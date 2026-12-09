#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "raylib/raylib.h"
#include "helpers/atlas.h"
#include <stdbool.h>

typedef struct GameObject
{
    // Transform
    Vector2 position;     // top-left corner
    Vector2 size;         // on-screen size
    float   rotation;     // degrees, around the center

    // Collision (offset and size relative to position)
    Vector2 hitboxOffset;
    Vector2 hitboxSize;   // if {0,0}, falls back to size

    // Rendering
    Texture2D texture;    // shared handle, not owned
    Rectangle source;     // region of the texture; {0,0,0,0} = whole texture
    Color     tint;

    // State
    bool isActive;
    bool isSolid;
} GameObject;

void      GameObjectInit(GameObject *go, Vector2 position, Vector2 size);
void      GameObjectSetSprite(GameObject *go, const Atlas *atlas, SpriteId id);
Rectangle GameObjectRect(const GameObject *go);
Rectangle GameObjectHitbox(const GameObject *go);
Vector2   GameObjectCenter(const GameObject *go);
bool      GameObjectsCollide(const GameObject *a, const GameObject *b);
void      GameObjectDraw(const GameObject *go);

#endif