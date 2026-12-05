#include "helpers/Animator.h"
#include "stdio.h"

void AnimatorSet(Animator *a, const Rectangle *frames, int count, float fps, bool loop)
{
    if (count > MAX_ANIM_FRAMES) count = MAX_ANIM_FRAMES;
    for (int i = 0; i < count; i++) a->frames[i] = frames[i];
    a->frameCount = count;
    a->fps = fps;
    a->loop = loop;
    AnimatorRestart(a);
}

void AnimatorSetRow(Animator *a, Rectangle *base,
                    float spacing, int count, float fps, bool loop)
{
    Rectangle tmp[MAX_ANIM_FRAMES];
    if (count > MAX_ANIM_FRAMES) count = MAX_ANIM_FRAMES;
    for (int i = 0; i < count; i++)
        tmp[i] = (Rectangle){ base->x + i * (base->width + spacing), base->y, base->width, base->height };

    AnimatorSet(a, tmp, count, fps, loop);
}

// void AnimatorSetRow(Animator *a, float startX, float y, float w, float h,
//                     float spacing, int count, float fps, bool loop)
// {
//     Rectangle tmp[MAX_ANIM_FRAMES];
//     if (count > MAX_ANIM_FRAMES) count = MAX_ANIM_FRAMES;
//     for (int i = 0; i < count; i++)
//         tmp[i] = (Rectangle){ startX + i * (w + spacing), y, w, h };

//     AnimatorSet(a, tmp, count, fps, loop);
// }

void AnimatorRestart(Animator *a)
{
    a->currentFrame = 0;
    a->timer = 0.f;
    a->finished = false;
}

void AnimatorUpdate(Animator *a, float delta, Rectangle *outSource)
{
    if (a->frameCount == 0) return;

    if (!a->finished && a->frameCount > 1 && a->fps > 0.f)
    {
        float frameTime = 1.f / a->fps;
        a->timer += delta;
        while (a->timer >= frameTime)
        {
            a->timer -= frameTime;
            if (++a->currentFrame >= a->frameCount)
            {
                if (a->loop) a->currentFrame = 0;
                else { a->currentFrame = a->frameCount - 1; a->finished = true; break; }
            }
        }
    }
    *outSource = a->frames[a->currentFrame];
}