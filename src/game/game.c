#include "game/game.h"

void InitGame(Game *game)           // once, after InitWindow
{
    *game = (Game){0};
    LoadAtlas(&game->atlas, "./resources/textures/atlas.png");
    //game->audio = AudioCreate();
    InitAudio();

    InitHud(&game->hud, &game->atlas);
    StartRun(game);
}

void StartRun(Game *game)
{
    UnloadBackground(&game->background);   // frees the island list (safe on a zeroed one)
    
    game->state = STATE_PLAYING;
    //AudioPlayMusic(game->audio, MUSIC_GAME);
    PlayMusic(MUSIC_MENU);

    initPlayer(&game->player, &game->atlas);
    InitBulletPool(&game->playerBulletPool, &game->atlas);
    InitBulletPool(&game->enemyBulletPool, &game->atlas);
    InitEnemyPool(&game->enemyPool, &game->atlas);

    InitSpawner(&game->enemySpawner, &game->enemyPool, SpawnEnemyFn,
                game->enemyPool.enemies[0].base.size, 2.0f, 1, 20.f);

    InitBackground(&game->background, &game->atlas,
                   (Rectangle){269, 369, 30, 30},(Vector2){30, 30},60.f);
}


void UpdatePlaying(Game *game, float delta)
{
    UpdatePlayer(&game->player, &game->playerBulletPool, delta);
    UpdateSpawner(&game->enemySpawner, delta);
    UpdateEnemyPool(&game->enemyPool, &game->enemyBulletPool, delta);
    UpdateBulletPool(&game->playerBulletPool, delta);
    UpdateBulletPool(&game->enemyBulletPool, delta);
    //AudioUpdate(game->audio);
    UpdateAudio();


    HandleCollisions(&game->player, &game->enemyPool, &game->playerBulletPool,
                     &game->enemyBulletPool, game->upgrades, MAX_UPGRADES);

    if (game->player.lives <= 0 && !game->player.isDead)
    game->state = STATE_GAME_OVER;
}

void UpdateGame(Game *game, float delta)
{
    UpdateBackground(&game->background, delta);
    
    switch (game->state)
    {
        case STATE_PLAYING:   UpdatePlaying(game, delta); break;
        case STATE_GAME_OVER: if (IsKeyPressed(KEY_ENTER)) StartRun(game); break;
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
}

void UnloadGame(Game *game)
{   
    UnloadBackground(&game->background);  
    UnloadAtlas(&game->atlas);
    DestroyBulletPool(&game->playerBulletPool);
    DestroyBulletPool(&game->enemyBulletPool);
    DestroyEnemyPool(&game->enemyPool);
    
    //AudioDestroy(game->audio);
    //game->audio = NULL;
    ShutdownAudio();
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Shooter");
    ChangeDirectory(GetApplicationDirectory());
    printf("%s", GetApplicationDirectory());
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

         UnloadGame(&game);

    CloseWindow();

    return 0;
}