
#include "raylib.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "raylib.h"
#include "player.h"
#include "GameConfig.h"
#include "enemy.h"
#include "collision.h"
#include "atlas.h"
int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Shooter");
    SetTargetFPS(GetMonitorRefreshRate(0));

    //init
    //C:/GameDev/1945/bin/resources/Textures/atlas.png
    Atlas atlas;
    LoadAtlas(&atlas, "./bin/resources/Textures/atlas.png");
    
    Player player = {0};
    initPlayer(&player);
    GameObjectSetSprite(&player.base, &atlas, SPRITE_PLAYER2);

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

    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();

        //Update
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
            ClearBackground(GRAY);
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