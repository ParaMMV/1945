#include "game/game.h"
int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Shooter");
    ChangeDirectory(GetApplicationDirectory()); //used to get the active directory
    SetTargetFPS(GetMonitorRefreshRate(0)); //adapts the window screen to use the monitor refresh rate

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

    UnloadGame(&game); //unloads all the loaded resources

    CloseWindow();

    return 0;
}