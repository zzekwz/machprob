#include "raylib.h"
#include "game.h"
#include "gameclock.h"

Texture2D scoreboard = {0}, valbox = {0};

void InitGame(road lanes[], Player *player, Obstacle obs[])
{
    InitLane(lanes);

    InitPlayer(player, lanes, GetScreenHeight() - 80.0f);

    InitObstacle(obs, lanes);

    InitClock();

    InitTimeOrb(lanes, obs);

    InitScore();

    InitScoreOrb(lanes, obs);

    InitScoreboard();
}

void UpdateGame(road lanes[], Player *player, Obstacle obs[])
{
    UpdateEnvironment();

    UpdatePlayer(player, lanes);

    UpdateClock();

    UpdateObstacle(obs, lanes);

    UpdateTimeOrb(lanes, obs);

    UpdateScore();

    UpdateScoreOrb(lanes, obs);

    if (CheckCollisionRecs(player->bounds, OrbHB))
    {
        int newLane = GetRandomValue(0, LANE_COUNT - 1);
        gameTime += 10.0f;
        OrbHB.x = lanes[newLane].bounds.x + (lanes[newLane].bounds.width - OrbHB.width) / 2;
        OrbHB.y = -350.0f;
    }
    if (CheckCollisionRecs(player->bounds, sOrbHB))
    {
        int newLane = GetRandomValue(0, LANE_COUNT - 1);
        score += 100.0f;
        sOrbHB.x = lanes[newLane].bounds.x + (lanes[newLane].bounds.width - sOrbHB.width) / 2;
        sOrbHB.y = -350.0f;
    }
}

void DrawGame(road lanes[], Player player, Obstacle obs[])
{
    ClearBackground(SKYBLUE);

    DrawLane(lanes);

    DrawEnvironment();

    DrawPlayer(player);

    DrawObstacle(obs);

    DrawTimeOrb();

    DrawScoreOrb();

    DrawClock();

    DrawScoreboard();

    DrawScore();
}

int CheckGameOver(Player player, Obstacle obs[])
{
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (CheckCollisionRecs(player.bounds, obs[i].bounds))
        {
            return 1;
        }
    }

    if (gameTime <= 0)
    {
        return 1;
    }

    return 0;
}

void InitScoreboard(void)
{
    valbox = LoadTexture("resources/value_box.png");
    scoreboard = LoadTexture("resources/scoreboard.png");
}

void DrawScoreboard(void)
{
    DrawTexture(scoreboard, 523, 0, WHITE);

    DrawText("SCORE",
             (149 - MeasureText("SCORE", 25)) / 2 + 537,
             20, 25, WHITE);

    DrawTexture(valbox, 537, 50, WHITE);
}

void UnloadGameTextures(void)
{
    if (scoreboard.id != 0) { UnloadTexture(scoreboard); scoreboard = (Texture2D){0}; }
    if (valbox.id != 0)     { UnloadTexture(valbox);     valbox = (Texture2D){0}; }
    if (timeOrb.id != 0)    { UnloadTexture(timeOrb);    timeOrb = (Texture2D){0}; }
    if (environment.id != 0){ UnloadTexture(environment);environment = (Texture2D){0}; }
    for (int i = 0; i < 8; i++)
    {
        if (obsText[i].id != 0) { UnloadTexture(obsText[i]); obsText[i] = (Texture2D){0}; }
    }
    if (playerText.id != 0) { UnloadTexture(playerText); playerText = (Texture2D){0}; }
    if (ScoreOrb.id != 0)   { UnloadTexture(ScoreOrb);   ScoreOrb = (Texture2D){0}; }
}
