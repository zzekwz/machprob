#include "gameclock.h"
#include "obstacle.h"
#include "raylib.h"

float gameTime = 30.0f;

Texture2D timeOrb;
Rectangle OrbHB = {0};
int orbLane;
float orbSpeed = 250.0f;
extern float scrollSpeed;

void InitClock(void)
{
    gameTime = 30.0f;
}

void UpdateClock(void)
{
    if (gameTime > 0)
    {
        gameTime -= GetFrameTime();
    }

    if (gameTime < 0)
    {
        gameTime = 0;
    }
}

void DrawClock(void)
{
    DrawText(TextFormat("TIME: %.1f", gameTime),
             (523 - MeasureText("TIME: 00.0", 20)) / 2,
             20, 20, WHITE);
}


int CheckCollisionOrb(Rectangle orb, const Obstacle obs[])
{
    Rectangle checkZone = {
        orb.x - 6.0f,
        orb.y - 90.0f,
        orb.width + 12.0f,
        orb.height + 180.0f
    };
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (CheckCollisionRecs(checkZone, obs[i].bounds))
        {
            return 1;
        }
    }
    return 0;
}

void orbSpawn(const road lanes[], const Obstacle obs[], float startY)
{
    OrbHB.width = 24;
    OrbHB.height = 24;
    float baseY = (startY < 0.0f) ? -36.0f : startY;
    int placed = 0;

    for (int step = 0; step < 10 && !placed; step++)
    {
        float candidateY = baseY - (step * 65.0f);
        for (int attempt = 0; attempt < LANE_COUNT; attempt++)
        {
            int laneIdx = (GetRandomValue(0, LANE_COUNT - 1) + attempt) % LANE_COUNT;
            OrbHB.x = lanes[laneIdx].bounds.x +
                      (lanes[laneIdx].bounds.width - OrbHB.width) / 2.0f;
            OrbHB.y = candidateY;
            if (!CheckCollisionOrb(OrbHB, obs))
            {
                orbLane = laneIdx;
                placed = 1;
                break;
            }
        }
    }

    if (!placed)
    {
        orbLane = GetRandomValue(0, LANE_COUNT - 1);
        OrbHB.x = lanes[orbLane].bounds.x +
                  (lanes[orbLane].bounds.width - OrbHB.width) / 2.0f;
        OrbHB.y = baseY - 650.0f;
    }
}

void InitTimeOrb(const road lanes[], const Obstacle obs[])
{
    timeOrb = LoadTexture("resources/timeorb.png");
    OrbHB.width = 24;
    OrbHB.height = 24;
    OrbHB.x = -100.0f;
    OrbHB.y = -100.0f;
}

void UpdateTimeOrb(const road lanes[], const Obstacle obs[])
{
    static float elapsedSinceStart = 0.0f;
    static float spawnIntervalTimer = 0.0f;
    static float lastGameTime = 30.0f;
    static int firstSpawnDone = 0;
    static int isActive = 0;

    if (gameTime > lastGameTime + 0.5f || (gameTime >= 29.95f && lastGameTime < 29.95f))
    {
        elapsedSinceStart = 0.0f;
        spawnIntervalTimer = 0.0f;
        firstSpawnDone = 0;
        isActive = 0;
        OrbHB.x = -100.0f;
        OrbHB.y = -100.0f;
    }
    lastGameTime = gameTime;

    float dt = GetFrameTime();
    orbSpeed = scrollSpeed;
    elapsedSinceStart += dt;

    if (!firstSpawnDone)
    {
        if (elapsedSinceStart >= 15.0f)
        {
            firstSpawnDone = 1;
            spawnIntervalTimer = 0.0f;
            isActive = 1;
            orbSpawn(lanes, obs, -36.0f);
        }
    }
    else
    {
        spawnIntervalTimer += dt;
        if (spawnIntervalTimer >= 10.0f)
        {
            while (spawnIntervalTimer >= 10.0f)
            {
                spawnIntervalTimer -= 10.0f;
            }
            isActive = 1;
            orbSpawn(lanes, obs, -36.0f);
        }
    }

    if (isActive)
    {
        if (OrbHB.y < -200.0f)
        {
            isActive = 0;
            OrbHB.x = -100.0f;
            OrbHB.y = -100.0f;
        }
        else
        {
            OrbHB.y += orbSpeed * dt;
            if (OrbHB.y > GetScreenHeight())
            {
                isActive = 0;
                OrbHB.x = -100.0f;
                OrbHB.y = -100.0f;
            }
        }
    }
    else
    {
        OrbHB.x = -100.0f;
        OrbHB.y = -100.0f;
    }
}
void DrawTimeOrb(void)
{
    if (OrbHB.y >= -OrbHB.height && OrbHB.y <= GetScreenHeight())
    {
        DrawTexture(timeOrb, OrbHB.x, OrbHB.y, WHITE);
    }
}
