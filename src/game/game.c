#include "game/game.h"

void InitGame(Game *game)
{
    *game = (Game){0};

    LoadAtlas(&game->atlas, "./bin/resources/Textures/atlas.png");

    initPlayer(&game->player, &game->atlas);

    initEnemy(&game->enemies[0]);

    BulletPool enemyBulletPool;
    BulletPool playerBulletPool;

    InitBulletPool(&game->playerBulletPool);
    InitBulletPool(&game->enemyBulletPool);

    InitBackground(
        &game->background,
        game->atlas.texture,
        (Rectangle){269, 369, 30, 30},
        (Vector2){64, 64},
        60.f
    );
}

void UpdateGame(Game *game, float delta)
{
    // Background
    UpdateBackground(&game->background, delta, GetScreenWidth(), GetScreenHeight());

    // Player
    UpdatePlayer(&game->player, &game->playerBulletPool, delta);

    UpdateBulletPool(&game->playerBulletPool, delta);
    UpdateBulletPool(&game->enemyBulletPool, delta);

    // Enemies
    for (int i = 0; i < 10; i++)
    {
        if (game->enemies[i].base.isActive)
            UpdateEnemy(&game->enemies[i], delta);
    }

    // Collisions
    HandleCollisions(
    &game->player,
    game->enemies,
    MAX_ENEMIES,
    &game->playerBulletPool,
    &game->enemyBulletPool,
    game->upgrades,
    MAX_UPGRADES
);
}

void DrawGame(Game *game)
{
    ClearBackground(BLUE);

    DrawBackground(
        &game->background,
        GetScreenWidth(),
        GetScreenHeight()
    );

    DrawPlayer(&game->player);

    DrawBulletPool(&game->playerBulletPool);
    DrawBulletPool(&game->enemyBulletPool);

    // Enemies
    for (int i = 0; i < 10; i++)
    {
        if (game->enemies[i].base.isActive)
            DrawEnemy(&game->enemies[i]);
    }
}

// void UnloadGame(Game *game)
// {
//     UnloadAtlas(&game->atlas);
// }


#include "raylib/raylib.h"
#include "game/Game.h"
#include "game/GameConfig.h"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Shooter");
    SetTargetFPS(GetMonitorRefreshRate(0));

    Game game = {0};

    InitGame(&game);

    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();

        UpdateGame(&game, delta);

        BeginDrawing();
            DrawGame(&game);
        EndDrawing();
    }

    // UnloadGame(&game);

    CloseWindow();

    return 0;
}