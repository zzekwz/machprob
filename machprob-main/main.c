#include "raylib.h"
#include "gamescreen.h"
#include "game.h"
#include "gameclock.h"
#include "lane.h"
#include "obstacle.h"
#include "player.h"
#include "score.h"
#include "menu.h"

int main(void){
    InitWindow(700, 700, "Late Na Ako");
    LoadScores();
    SetTargetFPS(60);

    InitMenu();

    GameScreen currentScreen = MENU;

    while (!WindowShouldClose())
    {
        UpdateScreen(&currentScreen);

        BeginDrawing();

        DrawScreen(&currentScreen);

        EndDrawing();
    }

    UnloadMenu();
    UnloadGameTextures();
    CloseWindow();
    return 0;
}
