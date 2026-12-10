#include "obstacle.h"

Texture2D obsText[8];
extern float scrollSpeed;

static void SetVehicleSize(Obstacle *o)
{
    switch (o->vehicletype)
    {
        case 0:
        case 1:
            o->bounds.width = 28;
            o->bounds.height = 50;
            break;

        case 2:
        case 3:
        case 4:
        case 5:
            o->bounds.width = 30;
            o->bounds.height = 84;
            break;

        case 6:
            o->bounds.width = 32;
            o->bounds.height = 125;
            break;

        case 7:
            o->bounds.width = 36;
            o->bounds.height = 42;
            break;
    }
}

void InitObstacle(Obstacle obs[], const road lanes[])
{
    obsText[0] = LoadTexture("resources/car2.png");
    obsText[1] = LoadTexture("resources/car3.png");
    obsText[2] = LoadTexture("resources/jeep1.png");
    obsText[3] = LoadTexture("resources/jeep2.png");
    obsText[4] = LoadTexture("resources/jeep3.png");
    obsText[5] = LoadTexture("resources/truck1.png");
    obsText[6] = LoadTexture("resources/truck2.png");
    obsText[7] = LoadTexture("resources/trike.png");
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obs[i].currentLane = GetRandomValue(0, LANE_COUNT - 1);
        obs[i].vehicletype = GetRandomValue(0, 7);
        SetVehicleSize(&obs[i]);
        obs[i].bounds.x = lanes[obs[i].currentLane].bounds.x
                        + (lanes[obs[i].currentLane].bounds.width
                        - obs[i].bounds.width) / 2;
        obs[i].bounds.y = -100 - (i * 180);
        obs[i].speed = scrollSpeed*GetFrameTime();
    }
}

void UpdateObstacle(Obstacle obs[], const road lanes[])
{
    float dt = GetFrameTime();
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obs[i].speed = scrollSpeed;
        obs[i].bounds.y += obs[i].speed * dt;
        if (obs[i].bounds.y > GetScreenHeight())
        {
            obs[i].currentLane = GetRandomValue(0, LANE_COUNT - 1);
            obs[i].vehicletype = GetRandomValue(0, 7);
            SetVehicleSize(&obs[i]);
            obs[i].bounds.x = lanes[obs[i].currentLane].bounds.x
                            + (lanes[obs[i].currentLane].bounds.width
                            - obs[i].bounds.width) / 2;
            obs[i].bounds.y = -obs[i].bounds.height;
            for (int j = 0; j < MAX_OBSTACLES; j++)
            {
                if (j == i || obs[j].currentLane != obs[i].currentLane)
                    continue;
                float minAllowedY = obs[j].bounds.y - obs[i].bounds.height - 20.0f;
                if (obs[i].bounds.y > minAllowedY)
                {
                    obs[i].bounds.y = minAllowedY;
                }
            }
        }
    }
}

void DrawObstacle(Obstacle obs[])
{
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        DrawTexture(obsText[obs[i].vehicletype],
                    obs[i].bounds.x,
                    obs[i].bounds.y,
                    WHITE);
    }
}
