#ifndef LANE_H
#define LANE_H

#include "raylib.h"

#define LANE_COUNT 4

typedef struct {
Rectangle bounds;
} road;

extern Texture2D environment;

void InitLane(road lanes[]);
void DrawLane(road lanes[]);
void DrawEnvironment(void);
void UpdateEnvironment(void);

#endif

