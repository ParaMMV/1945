#ifndef GAMECONFIG_H
#define GAMECONFIG_H

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define MAX_BULLETS 10 //maximum number of bullets on the screen
#define MAX_ENEMIES 5   //maximum number of enemies on the screen

#define HUD_HEIGHT_RATIO 0.15f 
#define HUD_HEIGHT (SCREEN_HEIGHT * HUD_HEIGHT_RATIO)
#define HUD_TOP (SCREEN_HEIGHT - HUD_HEIGHT)
#define PLAYFIELD_HEIGHT HUD_TOP

#endif