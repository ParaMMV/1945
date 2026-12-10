#define CLOVE_SUITE_NAME AnimatorTests
#include "helpers/Testing/clove-unit.h"
#include "helpers/Animator.h"

CLOVE_TEST(LoopWrapsToFirstFrame)
{
    Animator a = {0};
    Rectangle src = { 10, 20, 32, 32 };
    AnimatorSetRow(&a, &src, 1, 4, 10.f, true);     // 4 frames, 10 fps = 0.1 s each

    for (int i = 0; i < 4; i++) AnimatorUpdate(&a, 0.1f, &src);

    CLOVE_INT_EQ(0, a.currentFrame);
    CLOVE_IS_FALSE(a.finished);
}

CLOVE_TEST(OneShotFinishesOnLastFrame)
{
    Animator a = {0};
    Rectangle src = { 10, 20, 32, 32 };
    AnimatorSetRow(&a, &src, 1, 4, 10.f, false);

    AnimatorUpdate(&a, 5.0f, &src);                 // far more than needed

    CLOVE_IS_TRUE(a.finished);
    CLOVE_INT_EQ(3, a.currentFrame);
}