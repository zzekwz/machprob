#include "score.h"
#include "obstacle.h"

float score;
float scoreIncrement = 10;

void InitScore(void)
{
    score = 0.0f;
}

void UpdateScore(void)
{
   score += scoreIncrement * GetFrameTime();
}
void DrawScore(void)
{
    DrawText(TextFormat("%d", (int)score),550 , 55, 30, WHITE);
}

Texture2D ScoreOrb;
Rectangle sOrbHB = {0};
int sOrbLane;
float sOrbSpeed = 250.0;

void sOrbSpawn(const road lane[], const Obstacle obs[], float startY){
    sOrbHB.width = 24;
    sOrbHB.height = 24;

    sOrbLane = GetRandomValue(0, LANE_COUNT - 1);

    sOrbHB.x = lane[sOrbLane].bounds.x + (lane[sOrbLane].bounds.width - sOrbHB.width) / 2;

    sOrbHB.y = startY;

    int spawncheck = 0;
    while (spawncheck < 20)
    {
        int overlaps = 0;

        for (int i = 0; i < MAX_OBSTACLES; i++)
        {
            if (CheckCollisionRecs(sOrbHB, obs[i].bounds))
            {
                overlaps = 1;
                break;
            }
        }

        if (!overlaps)
        {
            break;
        }

        sOrbLane = GetRandomValue(0, LANE_COUNT - 1);
        sOrbHB.x = lane[sOrbLane].bounds.x + (lane[sOrbLane].bounds.width - sOrbHB.width) / 2;
        sOrbHB.y -= 120.0f;
        spawncheck++;
    }
}

void InitScoreOrb(const road lanes[], const Obstacle obs[]){
    ScoreOrb = LoadTexture("resources/scoreorb.png");
    sOrbSpawn(lanes, obs, -350.0f);
}

void UpdateScoreOrb(const road lanes[], const Obstacle obs[])
{
    float dt = GetFrameTime();

    sOrbHB.y += sOrbSpeed * dt;

    if (sOrbHB.y > GetScreenHeight())
    {
        sOrbSpawn(lanes, obs, -350.0f);
    }
}

void DrawScoreOrb(void){
    DrawTexture(ScoreOrb, sOrbHB.x, sOrbHB.y, WHITE);
}

