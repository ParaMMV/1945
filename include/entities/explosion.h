#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "entities/base/GameObject.h"
#include "helpers/Animator.h"
#include "helpers/atlas.h"
#include "helpers/SoundManager.h"

#define EXPLOSION_FRAMES 7    // number of frames in the animation
#define EXPLOSION_SPACING 2   // pixels between frames in the atlas
#define EXPLOSION_FPS 20.f    // animation speed

/// @brief turns a gameobject into an explosion
/// @param go gameobject to transform
/// @param anim animator that plays the explosion once
/// @param atlas atlas used to set the sprite
void BecomeExplosion(GameObject *go, Animator *anim, const Atlas *atlas);

#endif