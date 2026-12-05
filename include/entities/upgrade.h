#ifndef UPGRADE_H
#define UPGRADE_H

#include "raylib/raylib.h"
#include "entities/base/GameObject.h"

typedef enum UpgradeType { UPGRADE_HEALTH, UPGRADE_FIRE_RATE } UpgradeType;
typedef struct Upgrade
{
    GameObject base;
    UpgradeType type;
} Upgrade;

#endif