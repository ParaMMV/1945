#ifndef GAMECONFIG_H
#define GAMECONFIG_H

#define SCREEN_WIDTH  640
#define SCREEN_HEIGHT 480
#define MAX_BULLETS   10
#define MAX_ENEMIES   5
#define MAX_UPGRADES  3

#define HUD_HEIGHT_RATIO  0.15f                              
#define HUD_HEIGHT        (SCREEN_HEIGHT * HUD_HEIGHT_RATIO)
#define HUD_TOP           (SCREEN_HEIGHT - HUD_HEIGHT)
#define PLAYFIELD_HEIGHT  HUD_TOP  

//Background

#define ISLAND_TYPES 3


#endif