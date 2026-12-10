#ifndef GAMECLOCK_H
#define GAMECLOCK_H

#include "raylib.h"
#include "obstacle.h"
#include "player.h"
#include "gamescreen.h"

extern float gameTime;

extern Texture2D timeOrb;
extern Rectangle OrbHB;

void InitClock(void);
void DrawClock(void);
void UpdateClock(void);

void InitTimeOrb(const road lanes[], const Obstacle obs[]);
void DrawTimeOrb(void);
void UpdateTimeOrb(const road lanes[], const Obstacle obs[]);

int CheckCollisionOrb(Rectangle orb, const Obstacle obs[]);

#endif