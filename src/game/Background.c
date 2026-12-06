#include "game/Background.h"
#include <math.h>
#include <stdlib.h>

static void SpawnIsland(Background *bg, int screenWidth);

void InitBackground(Background *bg, Texture2D texture, Rectangle tile,
                    Vector2 tileSize, float scrollSpeed)
{
    bg->texture = texture;
    bg->tile = tile;
    bg->tileSize = tileSize;
    bg->scrollSpeed = scrollSpeed;
    bg->offset = 0.f;

    aiv_list_init(&bg->islands);
    bg->islandScale = 1.f;
    bg->islandSpeedFactor = 1.f;
    bg->spawnTimer = 0.f;
    bg->spawnInterval = 3.f;

    SetIslands(bg, 2.0f, 1.0f, 3.0f);
}

void SetIslands(Background *bg, float scale, float speedFactor, float spawnInterval)
{
    bg->islandScale = scale;
    bg->islandSpeedFactor = speedFactor;
    bg->spawnInterval = spawnInterval;
    bg->spawnTimer = 0.f;
}

static void SpawnIsland(Background *bg, int screenWidth)
{
    GameObject *go = malloc(sizeof *go);
    if (!go) { TraceLog(LOG_ERROR, "island alloc failed"); return; }

    Rectangle src = ISLAND_SOURCES[GetRandomValue(0, ISLAND_TYPES - 1)];
    Vector2 size = { src.width * bg->islandScale, src.height * bg->islandScale };

    int maxX = screenWidth - (int)size.x;
    if (maxX < 0) maxX = 0;
    Vector2 pos = { (float)GetRandomValue(0, maxX), -size.y };   // just above the screen

    GameObjectInit(go, pos, size, bg->texture);
    go->source = src;
    aiv_list_add(&bg->islands, go);
}

void UpdateBackground(Background *bg, float delta, int screenWidth, int screenHeight)
{
    bg->offset = fmodf(bg->offset + bg->scrollSpeed * delta, bg->tileSize.y);

    bg->spawnTimer += delta;
    if (bg->spawnTimer >= bg->spawnInterval)
    {
        bg->spawnTimer = 0.f;
        SpawnIsland(bg, screenWidth);
    }

    // move every island and remove the ones that left the screen, in one pass
    float speed = bg->scrollSpeed * bg->islandSpeedFactor;

    aiv_list_node_t *prev = NULL, *n = bg->islands.head;
    while (n)
    {
        GameObject *go = n->data;
        go->position.y += speed * delta;

        aiv_list_node_t *next = n->next;       // save before a possible removal
        if (go->position.y > screenHeight)
            free(aiv_list_remove_after(&bg->islands, prev));   // prev stays the same
        else
            prev = n;
        n = next;
    }
}

void DrawBackground(const Background *bg, int screenWidth, int screenHeight)
{
    // water tiles; start one tile above the screen so the scroll never shows a gap
    for (float y = bg->offset - bg->tileSize.y; y < screenHeight; y += bg->tileSize.y)
    {
        for (float x = 0; x < screenWidth; x += bg->tileSize.x)
        {
            Rectangle dst = { x, floorf(y), bg->tileSize.x, bg->tileSize.y };
            DrawTexturePro(bg->texture, bg->tile, dst, (Vector2){0, 0}, 0.f, WHITE);
        }
    }

    // islands on top of the water
    for (aiv_list_node_t *n = bg->islands.head; n; n = n->next)
        GameObjectDraw((GameObject *)n->data);
}

void UnloadBackground(Background *bg)
{
    while (!aiv_list_is_empty(&bg->islands))
        free(aiv_list_remove_after(&bg->islands, NULL));   // free each island
    aiv_list_destroy(&bg->islands);
}