#include "UI/HUD.h"
#include "game/GameConfig.h"

// approximate: verify with the debug viewer (small orange P-38 in the atlas)
static const Rectangle LIFE_ICON = { 4, 270, 30, 30 };

void InitHud(Hud *hud, const Atlas *atlas)
{
    hud->texture  = atlas->texture;
    hud->lifeIcon = LIFE_ICON;
}


void DrawHud(const Hud *hud, const Player *p)
{
    const int top = SCREEN_HEIGHT - HUD_HEIGHT;

    // panel
    DrawRectangle(0, top, SCREEN_WIDTH, HUD_HEIGHT, (Color){ 45, 45, 45, 255 });

    // lives: one icon per life
    for (int i = 0; i < p->lives; i++)
    {
        Rectangle dst = { 40.f + i * 50.f, top + 15.f, 40.f, 40.f };
        DrawTexturePro(hud->texture, hud->lifeIcon, dst, (Vector2){0, 0}, 0.f, WHITE);
    }

    // health bar
    float ratio = (float)p->health / (float)p->maxHealth;
    if (ratio < 0.f) ratio = 0.f;
    if (ratio > 1.f) ratio = 1.f;

    Rectangle bar = { 40.f, top + 65.f, 300.f, 22.f };
    DrawRectangleRec(bar, BLACK);
    DrawRectangle((int)bar.x, (int)bar.y, (int)(bar.width * ratio), (int)bar.height,
                  ratio > 0.3f ? GREEN : RED);          // turns red when low
    DrawRectangleLinesEx(bar, 2.f, GRAY);

    // score
    DrawText("SCORE:", 480, top + 30, 32, ORANGE);
    DrawText(TextFormat("%d", p->score), 480, top + 62, 32, YELLOW);
}