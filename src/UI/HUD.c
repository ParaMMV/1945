#include "UI/HUD.h"
#include "game/GameConfig.h"

void InitHud(Hud *hud, const Atlas *atlas)
{
    hud->atlas = atlas;
}

// Converts HUD-relative coordinates (0..1) into screen pixels
static Rectangle HudRect(Rectangle area, float x, float y, float w, float h)
{
    return (Rectangle){
        area.x + x * area.width,
        area.y + y * area.height,
        w * area.width,
        h * area.height};
}

// Draws the player's remaining lives
static void DrawLives(const Hud *hud, const Player *p, Rectangle area)
{
    Rectangle src = hud->atlas->regions[SPRITE_LIFE_ICON];

    float iconH = area.height * 0.40f;
    float iconW = iconH * ((float)src.width / src.height);

    for (int i = 0; i < p->lives; i++)
    {
        Rectangle dst = {
            area.x + area.width * 0.03f + i * iconW * 1.2f,
            area.y + area.height * 0.10f,
            iconW,
            iconH};

        DrawTexturePro(hud->atlas->texture, src, dst,
                       (Vector2){0, 0}, 0.f, WHITE);
    }
}

// Draws the player's health bar
static void DrawHealthBar(const Player *p, Rectangle area)
{
    float ratio = p->maxHealth > 0 ? (float)p->health / p->maxHealth : 0.f;

    ratio = Clamp(ratio, 0.f, 1.f);

    Rectangle bar = HudRect(area, 0.03f, 0.58f, 0.18f, 0.25f);

    DrawRectangleRec(bar, BLACK);

    DrawRectangle(
        (int)bar.x,
        (int)bar.y + 1,
        (int)(bar.width * ratio),
        (int)bar.height,
        ratio > 0.3f ? GREEN : RED);

    DrawRectangleLinesEx(bar, 2.f, GRAY);
}

// Draws the player's score
static void DrawScore(const Player *p, Rectangle area)
{
    int fontSize = (int)(area.height * 0.30f);

    Rectangle label = HudRect(area, 0.35f, 0.12f, 0, 0);
    Rectangle value = HudRect(area, 0.35f, 0.50f, 0, 0);

    DrawText("SCORE:", (int)label.x, (int)label.y,
             fontSize, ORANGE);

    DrawText(TextFormat("%06d", p->score),
             (int)value.x, (int)value.y,
             fontSize, YELLOW);
}

// Draws the game logo
static void DrawLogo(const Hud *hud, Rectangle area)
{
    Rectangle src = hud->atlas->regions[SPRITE_GAME_LOGO];

    float logoH = area.height * 0.90f;
    float logoW = logoH * ((float)src.width / src.height);

    Rectangle dst = {
        area.x + area.width - logoW - area.width * 0.01f,
        area.y + (area.height - logoH) / 2.f,
        logoW,
        logoH};

    DrawTexturePro(hud->atlas->texture, src, dst,
                   (Vector2){0, 0}, 0.f, WHITE);
}

// Main HUD drawing function
void DrawHud(const Hud *hud, const Player *p)
{
    const Rectangle area = {
        0,
        HUD_TOP,
        SCREEN_WIDTH,
        HUD_HEIGHT};

    DrawRectangleRec(area, (Color){45, 45, 45, 255});

    DrawLives(hud, p, area);
    DrawHealthBar(p, area);
    DrawScore(p, area);
    DrawLogo(hud, area);
}
