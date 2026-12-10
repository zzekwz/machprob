#include "raylib.h"
#include "lane.h"

int scrollY = 0;
float scrollSpeed = 250;

Rectangle destination = {
    0, 0,
    523, 700,
};
const int roadwidth = (700 / 5) * 4;
const int lanewidth = roadwidth / 6;
Texture2D environment;

void InitLane(road lanes[])
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    for (int i = 0; i < LANE_COUNT; i++) {
        lanes[i].bounds.x = 75 + (i*lanewidth);
        lanes[i].bounds.y = 0;
        lanes[i].bounds.width = lanewidth - 5;
        lanes[i].bounds.height = width;
    }


    environment = LoadTexture("resources/road.png");
}

void DrawLane(road lanes[])
{
    for (int i = 0; i < LANE_COUNT; i++) {
        DrawRectangleRec(lanes[i].bounds, DARKGRAY);
    }
}

void DrawEnvironment(void)
{
    Rectangle source = {
    0,
    scrollY,
    523,
    700
};
    DrawTexturePro(environment, source, destination, (Vector2){0, 0}, 0, WHITE);
}

void UpdateEnvironment(void)
{
    scrollY -= scrollSpeed * GetFrameTime();
    scrollSpeed = scrollSpeed + 2*GetFrameTime();
}
