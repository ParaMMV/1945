#include "helpers/atlas.h"

void LoadAtlas(Atlas *atlas, const char *path)
{
    atlas->texture = LoadTexture(path);

    atlas->regions[SPRITE_PLAYER] = (Rectangle){4, 400, 64, 64};
    atlas->regions[SPRITE_BULLET] = (Rectangle){268, 103, 31, 31};

    atlas->regions[SPRITE_ENEMY] = (Rectangle){4, 466, 31, 31};

    atlas->regions[SPRITE_EXPLOSION] = (Rectangle){4, 301, 64, 64};

    atlas->regions[SPRITE_WATER] = (Rectangle){269, 369, 30, 30};
    atlas->regions[SPRITE_ISLAND_0] = (Rectangle){104, 500, 63, 64};
    atlas->regions[SPRITE_ISLAND_1] = (Rectangle){168, 500, 63, 64};
    atlas->regions[SPRITE_ISLAND_2] = (Rectangle){234, 500, 63, 64};

    atlas->regions[SPRITE_LIFE_ICON] = (Rectangle){202, 268, 31, 31};

    atlas->regions[SPRITE_GAME_LOGO] = (Rectangle){103, 577, 275, 138};
}

void UnloadAtlas(Atlas *atlas)
{
    UnloadTexture(atlas->texture);
}
