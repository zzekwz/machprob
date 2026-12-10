#ifndef SCORE_H
#define SCORE_H

#include "raylib.h"
#include "obstacle.h"

extern float score;
extern float scoreIncrement;

void InitScore(void);
void DrawScore(void);
void UpdateScore(void);

extern Texture2D ScoreOrb;
extern Rectangle sOrbHB;
void InitScoreOrb(const road lanes[], const Obstacle obs[]);;
void DrawScoreOrb(void);
void UpdateScoreOrb(const road lanes[], const Obstacle obs[]);


#endif // SCORE_H
