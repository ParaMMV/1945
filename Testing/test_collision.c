#define CLOVE_SUITE_NAME CollisionTests
#include "helpers/Testing/clove-unit.h"
#include "entities/base/GameObject.h"

CLOVE_TEST(NonSolidObjectIsIgnored)
{
    GameObject a, b;
    GameObjectInit(&a, (Vector2){0, 0}, (Vector2){10, 10});
    GameObjectInit(&b, (Vector2){5, 5}, (Vector2){10, 10});

    CLOVE_IS_TRUE(GameObjectsCollide(&a, &b));
    b.isSolid = false;
    CLOVE_IS_FALSE(GameObjectsCollide(&a, &b));

    //this test was actually useful, forgot to include the isSolid check in the collide function :D
}
