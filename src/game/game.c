#include "game/game.h"

void InitGame(Game *game) // once, after InitWindow
{
    *game = (Game){0};
    LoadAtlas(&game->atlas, "./resources/textures/atlas.png");
    InitAudio();

    InitHud(&game->hud, &game->atlas);
    StartRun(game);
}

void StartRun(Game *game)
{
    //i unload all the resources before a new run
    UnloadBackground(&game->background); // frees the island list (safe on a zeroed one)

    DestroyBulletPool(&game->playerBulletPool);
    DestroyBulletPool(&game->enemyBulletPool);
    DestroyEnemyPool(&game->enemyPool);

    game->state = STATE_PLAYING;
    PlayMusic(MUSIC_MENU);

    InitPlayer(&game->player, &game->atlas);
    InitBulletPool(&game->playerBulletPool, &game->atlas);
    InitBulletPool(&game->enemyBulletPool, &game->atlas);
    InitEnemyPool(&game->enemyPool, &game->atlas);

    InitSpawner(&game->enemySpawner, &game->enemyPool,game->enemyPool.enemies[0].base.size, 2.0f);

    InitBackground(&game->background, &game->atlas);
}

void UpdatePlaying(Game *game, float delta)
{
    UpdatePlayer(&game->player, &game->playerBulletPool, delta);
    UpdateSpawner(&game->enemySpawner, delta);
    UpdateEnemyPool(&game->enemyPool, &game->enemyBulletPool, delta);
    UpdateBulletPool(&game->playerBulletPool, delta);
    UpdateBulletPool(&game->enemyBulletPool, delta);

    UpdateAudio();

    HandleCollisions(&game->player, &game->enemyPool, &game->playerBulletPool,&game->enemyBulletPool);
    if (game->player.lives <= 0 && !game->player.isDead)
        game->state = STATE_GAME_OVER;
}

void UpdateGame(Game *game, float delta)
{
    UpdateBackground(&game->background, delta);

    switch (game->state)
    {
    case STATE_PLAYING:
        UpdatePlaying(game, delta);
        break;
    case STATE_GAME_OVER:
        if (IsKeyPressed(KEY_ENTER))
            StartRun(game);
        break;
    }
}

void DrawGame(Game *game)
{
    ClearBackground(BLUE);

    DrawBackground(&game->background);

    DrawPlayer(&game->player);
    DrawEnemyPool(&game->enemyPool);

    DrawBulletPool(&game->playerBulletPool);
    DrawBulletPool(&game->enemyBulletPool);

    DrawHud(&game->hud, &game->player);

    if (game->state == STATE_GAME_OVER)
    {
        DrawText("GAME OVER", SCREEN_WIDTH * 0.5f - MeasureText("GAME OVER", 40) * 0.5f, SCREEN_HEIGHT * 0.5f - HUD_HEIGHT, 40, RED);
        DrawText("Press enter to restart :)", SCREEN_WIDTH * 0.5f - MeasureText("Press enter to restart :)", 20) * 0.5f, SCREEN_HEIGHT * 0.5f + 50 - HUD_HEIGHT, 20, RED);
    }
}

void UnloadGame(Game *game)
{
    UnloadBackground(&game->background);
    UnloadAtlas(&game->atlas);
    DestroyBulletPool(&game->playerBulletPool);
    DestroyBulletPool(&game->enemyBulletPool);
    DestroyEnemyPool(&game->enemyPool);

    ShutdownAudio();
}

// int main(void)
// {
//     InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Shooter");
//     ChangeDirectory(GetApplicationDirectory()); //used to get the active directory
//     SetTargetFPS(GetMonitorRefreshRate(0)); //adapts the window screen to use the monitor refresh rate

//     Game game = {0};

//     InitGame(&game);

//     while (!WindowShouldClose())
//     {
//         float delta = GetFrameTime();

//         UpdateGame(&game, delta);

//         BeginDrawing();
//         DrawGame(&game);
//         EndDrawing();
//     }

//     UnloadGame(&game); //unloads all the loaded resources

//     CloseWindow();

//     return 0;
// }