#ifndef ANIMATOR_H
#define ANIMATOR_H

#include "raylib/raylib.h"
#include <stdbool.h>

#define MAX_ANIM_FRAMES 16 // maximum frames an animation can hold

/// @brief frame-by-frame sprite animation
typedef struct Animator
{
    Rectangle frames[MAX_ANIM_FRAMES]; // source rectangle of each frame
    int frameCount;                    // number of frames in use
    int currentFrame;                  // index of the current frame
    float fps;                         // frames per second
    float timer;                       // time since the last frame change
    bool loop;                         // true if the animation repeats
    bool finished;                     // true once a non-looping animation ends
} Animator;

/// @brief sets the animation from a list of frames and restarts it
/// @param a animator to set
/// @param frames source rectangles of the frames
/// @param count number of frames
/// @param fps frames per second
/// @param loop true to repeat the animation
void AnimatorSet(Animator *a, const Rectangle *frames, int count, float fps, bool loop);

/// @brief sets the animation from a row of equally sized frames and restarts it
/// @param a animator to set
/// @param base source rectangle of the first frame
/// @param spacing pixels between frames
/// @param count number of frames
/// @param fps frames per second
/// @param loop true to repeat the animation
void AnimatorSetRow(Animator *a, const Rectangle *base, float spacing, int count, float fps, bool loop);

/// @brief goes back to the first frame
/// @param a animator to restart
void AnimatorRestart(Animator *a);

/// @brief advances the animation and writes the current frame
/// @param a animator to update
/// @param delta delta time
/// @param outSource receives the current frame's source rectangle
void AnimatorUpdate(Animator *a, float delta, Rectangle *outSource);

#endif