// explosion.c
#include "entities/explosion.h"
#include "helpers/SoundManager.h"

void BecomeExplosion(GameObject *go, Animator *anim, const Atlas *atlas)
{
    Vector2 c = GameObjectCenter(go);
    float size = go->size.x * 1.5f;

    go->size     = (Vector2){ size, size };
    go->position = (Vector2){ c.x - size / 2, c.y - size / 2 };   // stays centered
    go->rotation = (float)GetRandomValue(0, 359);
    go->tint     = WHITE;
    go->isSolid  = false;

    GameObjectSetSprite(go, atlas, SPRITE_EXPLOSION);             // source = frame 0
    AnimatorSetRow(anim, &go->source, EXPLOSION_SPACING,
                   EXPLOSION_FRAMES, EXPLOSION_FPS, false);       // plays once

    PlaySfx(SFX_EXPLOSION);
}