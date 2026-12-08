
#include "raylib/raylib.h"
#include "entities/base/GameObject.h"

// Sets sensible defaults: active, white tint, no rotation, hitbox = size
 void GameObjectInit(GameObject *go, Vector2 position, Vector2 size)
{
    go->texture = (Texture2D){0};
    go->position     = position;
    go->size         = size;
    go->rotation     = 0.f;
    go->hitboxOffset = (Vector2){0, 0};
    go->hitboxSize   = (Vector2){0, 0};
    go->source       = (Rectangle){0, 0, 0, 0};
    go->tint         = WHITE;
    go->isActive     = true;
}

void GameObjectSetSprite(GameObject *go, const Atlas *atlas, SpriteId id)
{
    go->texture = atlas->texture;
    go->source  = atlas->regions[id];
}


Rectangle GameObjectRect(const GameObject *go)
{
    return (Rectangle){ go->position.x, go->position.y, go->size.x, go->size.y };
}

 Rectangle GameObjectHitbox(const GameObject *go)
{
    Vector2 hs = (go->hitboxSize.x > 0 && go->hitboxSize.y > 0) ? go->hitboxSize : go->size;
    return (Rectangle){
        go->position.x + go->hitboxOffset.x,
        go->position.y + go->hitboxOffset.y,
        hs.x, hs.y
    };
}

 Vector2 GameObjectCenter(const GameObject *go)
{
    return (Vector2){ go->position.x + go->size.x / 2, go->position.y + go->size.y / 2 };
}

bool GameObjectsCollide(const GameObject *a, const GameObject *b)
{
    return a->isActive && b->isActive &&
           CheckCollisionRecs(GameObjectHitbox(a), GameObjectHitbox(b));
}

 void GameObjectDraw(const GameObject *go)
{
    if (!go->isActive) return;

    if (go->texture.id == 0)   // debug
    {
        DrawRectanglePro(GameObjectRect(go), (Vector2){0, 0}, go->rotation, go->tint);
        return;
    }


    Rectangle src = go->source;
    if (src.width == 0 || src.height == 0)
        src = (Rectangle){ 0, 0, (float)go->texture.width, (float)go->texture.height };

    // Rotate around the center: move the destination to the center, set origin to half size
    Rectangle dst = {
        go->position.x + go->size.x / 2,
        go->position.y + go->size.y / 2,
        go->size.x,
        go->size.y
    };
    Vector2 origin = { go->size.x / 2, go->size.y / 2 };

    DrawTexturePro(go->texture, src, dst, origin, go->rotation, go->tint);
}
