#ifndef ANIMATOR_H
#define ANIMATOR_H

#include "raylib.h"
#include <stdbool.h>

#define MAX_ANIM_FRAMES 16

typedef struct Animator
{
    Rectangle frames[MAX_ANIM_FRAMES];
    int   frameCount;
    int   currentFrame;
    float fps;
    float timer;
    bool  loop;
    bool  finished;
} Animator;

void AnimatorSet(Animator *a, const Rectangle *frames, int count, float fps, bool loop);
void AnimatorSetRow(Animator *a, float startX, float y, float w, float h, float spacing, int count, float fps, bool loop);
void AnimatorRestart(Animator *a);
void AnimatorUpdate(Animator *a, float delta, Rectangle *outSource);   // writes the current frame

#endif