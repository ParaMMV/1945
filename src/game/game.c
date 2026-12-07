#include "game/game.h"

void InitGame(Game *game)
{
    *game = (Game){0};

    LoadAtlas(&game->atlas, "./bin/resources/Textures/atlas.png");

    initPlayer(&game->player, &game->atlas);

    InitBulletPool(&game->playerBulletPool,&game->atlas);

    InitBulletPool(&game->enemyBulletPool,&game->atlas);
    InitEnemyPool(&game->enemyPool, &game->atlas);

    InitSpawner(&game->enemySpawner, &game->enemyPool, SpawnEnemyFn,game->enemyPool.enemies[0].base.size,2.0f,1, 20.f);    

    InitBackground(&game->background,game->atlas.texture,(Rectangle){269, 369, 30, 30},(Vector2){64, 64},60.f);
}

void UpdateGame(Game *game, float delta)
{
    // Background
    UpdateBackground(&game->background, delta);

    // Player
    UpdatePlayer(&game->player, &game->playerBulletPool, delta);

    // Enemies
    UpdateEnemyPool(&game->enemyPool, &game->enemyBulletPool, delta);

    // Bullets
    UpdateBulletPool(&game->playerBulletPool, delta);
    UpdateBulletPool(&game->enemyBulletPool, delta);

    UpdateSpawner(&game->enemySpawner, delta);
    //UpdateSpawner(&game->upgradeSpawner, delta);



    // Collisions
    HandleCollisions(&game->player,&game->enemyPool,&game->playerBulletPool,&game->enemyBulletPool,game->upgrades,MAX_UPGRADES);
}

void DrawGame(Game *game)
{
    ClearBackground(BLUE);

    DrawBackground(&game->background);

    DrawPlayer(&game->player);
    DrawEnemyPool(&game->enemyPool);

    DrawBulletPool(&game->playerBulletPool);
    DrawBulletPool(&game->enemyBulletPool);
}

// void UnloadGame(Game *game)
// {
//     UnloadAtlas(&game->atlas);
// }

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