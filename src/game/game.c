#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "raylib/raylib.h"
#include "entities/player.h"
#include "game/GameConfig.h"
#include "entities/enemy.h"
#include "entities/base/collision.h"
#include "helpers/atlas.h"
#include "game/Background.h"
int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Shooter");
    SetTargetFPS(GetMonitorRefreshRate(0));

    //init
    Atlas atlas;
    LoadAtlas(&atlas, "./bin/resources/Textures/atlas.png");
    
    Player player = {0};
    initPlayer(&player,&atlas);

    Enemy enemy = {0};
    initEnemy(&enemy);
 
    Enemy enemies[10] = {0};
    enemies[0]=enemy;

    Upgrade upgrades[10]= {0};
    Upgrade upgrade = {0};
    upgrades[0]=upgrade;

    Bullet enemyBullet= {0};
    Bullet enemyBullets[10]={0};
    enemyBullets[0]= enemyBullet;
    
    Background bg = {0};
    BackgroundInit(&bg, atlas.texture,(Rectangle){ 269, 369, 30, 30 }, (Vector2){ 64, 64 }, 60.f);


    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();

        //Update
        BackgroundUpdate(&bg,delta);
        UpdatePlayer(&player, delta);
        for (int i = 0; i < MAX_BULLETS; i++)
        {
            if (player.bullets[i].base.isActive)
                UpdateBullet(&player.bullets[i], delta);

        }

        if(enemies[0].base.isActive)
        UpdateEnemy(&enemies[0], delta);

        HandleCollisions(&player, enemies,1,enemyBullets,1,upgrades, 1);

        //Drawing
        BeginDrawing();
            ClearBackground(BLUE);
            BackgroundDraw(&bg, GetScreenWidth(), GetScreenHeight());
            DrawPlayer(&player);
            for (int i = 0; i < MAX_BULLETS; i++)
            {
                if (player.bullets[i].base.isActive)
                    DrawBullet(&player.bullets[i]);
            }

            if(enemies[0].base.isActive)
            DrawEnemy(&enemies[0]);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}