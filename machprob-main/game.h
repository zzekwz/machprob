#ifndef GAME_H
#define GAME_H
#include "raylib.h"
#include "lane.h"
#include "player.h"
#include "obstacle.h"
#include "gameclock.h"
#include "score.h"
extern Texture2D scoreboard, valbox;
void InitGame(road lanes[], Player *player, Obstacle obs[]);
void UpdateGame(road lanes[], Player *player, Obstacle obs[]);
void DrawGame(road lanes[], Player player, Obstacle obs[]);

void InitScoreboard(void);
void DrawScoreboard(void);

void UnloadGameTextures(void);

int CheckGameOver(Player player, Obstacle obs[]);

#endif
