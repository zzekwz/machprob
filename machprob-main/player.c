#include "player.h"
#include "raylib.h"
#include "raymath.h"

Texture2D playerText;
float bikeAnimSpeed = 8;
float ScrollX = 0;

void InitPlayer(Player *player, const road lane[], float startY)
{
    player->currentLane = 1;
    player->bounds.width = 18.0f;
    player->bounds.height = 41.0f;
    player->bounds.x = lane[player->currentLane].bounds.x
                     + (lane[player->currentLane].bounds.width
                     - player->bounds.width) / 2;
    player->bounds.y = startY;
    player->speed = 250.0f;
    playerText = LoadTexture("resources/bike_spritesheet.png");
}

void UpdatePlayer(Player *player, const road lane[])
{
    float dt = GetFrameTime();
    if ((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
        && player->currentLane > 0)
    {
        player->currentLane--;
    }
    if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
        && player->currentLane < LANE_COUNT - 1)
    {
        player->currentLane++;
    }
    float targetX = lane[player->currentLane].bounds.x
                  + (lane[player->currentLane].bounds.width
                  - player->bounds.width) / 2;
    player->bounds.x = Lerp(player->bounds.x, targetX, 5.0f * dt);
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        player->bounds.y -= player->speed * dt;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        player->bounds.y += player->speed * dt;
    if (player->bounds.y < 0.0f)
        player->bounds.y = 0.0f;
    if (player->bounds.y > GetScreenHeight() - player->bounds.height)
        player->bounds.y = GetScreenHeight() - player->bounds.height;
    ScrollX += bikeAnimSpeed * dt;
}

void DrawPlayer(Player player)
{
    int frameX = 0;
    if (playerText.width >= 18)
    {
        int totalFrames = playerText.width / 18;
        frameX = (((int)ScrollX % totalFrames) + totalFrames) % totalFrames * 18;
    }
    Rectangle source = {
        frameX,
        0,
        18,
        41
    };
    Rectangle destination = {
        player.bounds.x,
        player.bounds.y,
        player.bounds.width,
        player.bounds.height
    };
    DrawTexturePro(playerText, source, destination, (Vector2){0, 0}, 0, WHITE);
}
