// explosion.h
#include "entities/base/GameObject.h"
#include "helpers/Animator.h"
#include "helpers/atlas.h"

#define EXPLOSION_FRAMES   7
#define EXPLOSION_SPACING  2
#define EXPLOSION_FPS      20.f

void BecomeExplosion(GameObject *go, Animator *anim, const Atlas *atlas);