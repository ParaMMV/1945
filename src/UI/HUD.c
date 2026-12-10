#include "UI/HUD.h"
#include "game/GameConfig.h"

void InitHud(Hud *hud, const Atlas *atlas)
{
    hud->atlas = atlas;
}

// Converts a rectangle in HUD-relative units (0..1) to screen pixels
static Rectangle HudRect(Rectangle area, float x, float y, float w, float h)
{
    return (Rectangle){area.x + x * area.width, area.y + y * area.height,
                       w * area.width, h * area.height};
}

void DrawHud(const Hud *hud, const Player *p)
{
    const Rectangle area = {0, HUD_TOP, SCREEN_WIDTH, HUD_HEIGHT};

    // drawing the hud panel
    DrawRectangleRec(area, (Color){45, 45, 45, 255});

    Rectangle src = hud->atlas->regions[SPRITE_LIFE_ICON];
    float iconH = area.height * 0.40f;
    float iconW = iconH * (src.width / src.height);
    
    for (int i = 0; i < p->lives; i++)  //Draw the life icons
    {
        Rectangle dst = {area.x + area.width * 0.03f + i * iconW * 1.2f,
                         area.y + area.height * 0.10f, iconW, iconH};
        DrawTexturePro(hud->atlas->texture, src, dst, (Vector2){0, 0}, 0.f, WHITE);
    }

    // health bar
    float ratio = (float)p->health / (float)p->maxHealth;
    if (ratio < 0.f)
        ratio = 0.f;
    if (ratio > 1.f)
        ratio = 1.f;

    Rectangle bar = HudRect(area, 0.03f, 0.58f, 0.18f, 0.25f);
    DrawRectangleRec(bar, BLACK);
    DrawRectangle((int)bar.x, (int)bar.y+1, (int)(bar.width * ratio), (int)bar.height,
                  ratio > 0.3f ? GREEN : RED); //if the health is low, the colour changes
    DrawRectangleLinesEx(bar, 2.f, GRAY);

    //Score Text
    int fontSize = (int)(area.height * 0.30f);
    Rectangle label = HudRect(area, 0.35f, 0.12f, 0, 0);
    Rectangle value = HudRect(area, 0.35f, 0.50f, 0, 0);
    DrawText("SCORE:", (int)label.x, (int)label.y, fontSize, ORANGE);
    DrawText(TextFormat("%06d", p->score), (int)value.x, (int)value.y, fontSize, YELLOW);

    // Game Logo
    Rectangle logoSrc = hud->atlas->regions[SPRITE_GAME_LOGO];

    float logoH = area.height * 0.90f;
    float logoW = logoH * (logoSrc.width / logoSrc.height);

    Rectangle logoDst = {
        area.x + area.width - logoW - area.width * 0.01f,
        area.y + (area.height - logoH) / 2.0f,
        logoW,
        logoH};

    DrawTexturePro(hud->atlas->texture, logoSrc, logoDst, (Vector2){0, 0}, 0.0f, WHITE);
}