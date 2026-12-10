#include "raylib.h"
#include "raymath.h"
#include "menu.h"
#include "Score.h"
#include <stdio.h>
#include <string.h>

#define SCORE_FILE "resources/saveFile.txt"
#define MAX_SCORES 5
#define NAME_LENGTH 19



PlayerScore topScores[MAX_SCORES] = {
    {"Player 1", 0},
    {"Player 2", 0},
    {"Player 3", 0},
    {"Player 4", 0},
    {"Player 5", 0},
};

Texture2D menu = {0};

static int selectedIndex = 0;
static float selectorY = 410.0f;

static int goSelectedIndex = 0;
static float goSelectorY = 415.0f;

char inputName[NAME_LENGTH + 1] = {0};
int inputNameLen = 0;
int qualifiesTop5 = 0;
int scoreSubmitted = 0;


//==================================================
// MENU INITIALIZATION
//==================================================

void InitMenu(void)
{
    if (menu.id == 0)
    {
        menu = LoadTexture("resources/menu.png");
    }
}

void UnloadMenu(void)
{
    if (menu.id != 0)
    {
        UnloadTexture(menu);
        menu = (Texture2D){0};
    }
}


//==================================================
// LEADERBOARD
//==================================================

void LoadScores(void)
{
    FILE *saveFile = fopen(SCORE_FILE, "r");

    if (saveFile == NULL)
    {
        return;
    }

    int inputs = 0;

    while (inputs < MAX_SCORES)
    {
        int loadedScore = 0;
        char loadedName[NAME_LENGTH + 1] = {0};

        int parsed = fscanf(saveFile, "%d %19s",
                            &loadedScore, loadedName);

        if (parsed != 2)
        {
            break;
        }

        topScores[inputs].score = loadedScore;

        snprintf(topScores[inputs].name,
                 sizeof(topScores[inputs].name),
                 "%s", loadedName);

        inputs++;
    }

    fclose(saveFile);
}

void SaveScores(void)
{
    FILE *saveFile = fopen(SCORE_FILE, "w");

    if (saveFile == NULL)
    {
        return;
    }

    for (int i = 0; i < MAX_SCORES; i++)
    {
        const char *safeName =
            (topScores[i].name[0] != '\0') ?
            topScores[i].name : "Player";

        fprintf(saveFile, "%d %s\n",
                topScores[i].score, safeName);
    }

    fclose(saveFile);
}

int QualifiesForTop5(int finalScore)
{
    if (finalScore <= 0)
    {
        return 0;
    }

    for (int i = 0; i < MAX_SCORES; i++)
    {
        if (finalScore > topScores[i].score)
        {
            return 1;
        }
    }

    return 0;
}

void SubmitScore(const char *playerName, int newScore)
{
    if (newScore <= 0)
    {
        return;
    }

    int insertIndex = -1;

    for (int i = 0; i < MAX_SCORES; i++)
    {
        if (newScore > topScores[i].score)
        {
            insertIndex = i;
            break;
        }
    }

    if (insertIndex == -1)
    {
        return;
    }

    for (int i = MAX_SCORES - 1; i > insertIndex; i--)
    {
        topScores[i] = topScores[i - 1];
    }

    if (playerName != NULL && playerName[0] != '\0')
    {
        snprintf(topScores[insertIndex].name,
                 sizeof(topScores[insertIndex].name),
                 "%.*s", NAME_LENGTH, playerName);
    }
    else
    {
        snprintf(topScores[insertIndex].name,
                 sizeof(topScores[insertIndex].name),
                 "Player");
    }

    topScores[insertIndex].score = newScore;

    SaveScores();
}


//==================================================
// USERNAME INPUT
//==================================================

void ResetNameInput(void)
{
    inputName[0] = '\0';
    inputNameLen = 0;
    qualifiesTop5 = 0;
    scoreSubmitted = 0;
}

void UpdateNameInput(void)
{
    int ch = GetCharPressed();

    while (ch > 0)
    {
        if (ch >= 32 && ch <= 126 &&
            ch != ' ' && inputNameLen < NAME_LENGTH)
        {
            inputName[inputNameLen++] = (char)ch;
            inputName[inputNameLen] = '\0';
        }

        ch = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && inputNameLen > 0)
    {
        inputName[--inputNameLen] = '\0';
    }
}

void DrawNamePrompt(int finalScore)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    const char *bannerText = "NEW TOP 5 SCORE!";

    DrawText(bannerText,
             (width - MeasureText(bannerText, 30)) / 2,
             height / 2 - 125, 30, GOLD);

    const char *scoreText = TextFormat("Score: %d", finalScore);

    DrawText(scoreText,
             (width - MeasureText(scoreText, 24)) / 2,
             height / 2 - 82, 24, WHITE);

    const char *promptText = "Enter username:";

    DrawText(promptText,
             (width - MeasureText(promptText, 22)) / 2,
             height / 2 - 36, 22, WHITE);

    int boxWidth = 280;
    int boxHeight = 40;
    int boxX = (width - boxWidth) / 2;
    int boxY = height / 2 + 2;

    DrawRectangle(boxX, boxY, boxWidth, boxHeight, DARKGRAY);
    DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, YELLOW);

    const char *shownName =
        (inputNameLen > 0) ? inputName : "_";

    int textWidth = MeasureText(shownName, 24);

    DrawText(shownName,
             boxX + (boxWidth - textWidth) / 2,
             boxY + (boxHeight - 24) / 2,
             24, YELLOW);

    const char *saveHint = "Press ENTER to save";

    DrawText(saveHint,
             (width - MeasureText(saveHint, 18)) / 2,
             boxY + boxHeight + 14, 18, LIGHTGRAY);
}


//==================================================
// MAIN MENU
//==================================================

void UpdateMenu(GameScreen *currentScreen)
{
    int width = GetScreenWidth();

    Rectangle startButton = {
        (width - 180) / 2, 410, 180, 32
    };

    Rectangle scoreButton = {
        (width - 180) / 2, 448, 180, 32
    };

    Rectangle exitButton = {
        (width - 180) / 2, 486, 180, 32
    };

    Vector2 mouse = GetMousePosition();

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    {
        selectedIndex = (selectedIndex + 2) % 3;
    }

    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        selectedIndex = (selectedIndex + 1) % 3;
    }

    if (CheckCollisionPointRec(mouse, startButton))
    {
        selectedIndex = 0;
    }
    else if (CheckCollisionPointRec(mouse, scoreButton))
    {
        selectedIndex = 1;
    }
    else if (CheckCollisionPointRec(mouse, exitButton))
    {
        selectedIndex = 2;
    }

    int triggered =
        IsKeyPressed(KEY_ENTER) ||
        IsKeyPressed(KEY_SPACE) ||
        (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        (CheckCollisionPointRec(mouse, startButton) ||
         CheckCollisionPointRec(mouse, scoreButton) ||
         CheckCollisionPointRec(mouse, exitButton)));

    if (triggered)
    {
        if (selectedIndex == 0)
        {
            *currentScreen = GAMEPLAY;
        }
        else if (selectedIndex == 1)
        {
            *currentScreen = SCORESCREEN;
        }
        else if (selectedIndex == 2)
        {
            CloseWindow();
        }
    }
}

void DrawMenu(void)
{
    int width = GetScreenWidth();
    float dt = GetFrameTime();

    if (menu.id != 0)
    {
        DrawTexture(menu, 0, 0, WHITE);
    }

    float targetY = 410.0f + (selectedIndex * 38.0f);

    selectorY = Lerp(selectorY, targetY, 14.0f * dt);

    Rectangle selectorBar = {
        (width - 196) / 2, selectorY, 196, 32
    };

    DrawRectangleRec(selectorBar, ColorAlpha(BLACK, 0.78f));
    DrawRectangleLinesEx(selectorBar, 2.0f, YELLOW);

    DrawText("START",
             (width - MeasureText("START", 22)) / 2,
             415, 22,
             (selectedIndex == 0) ? YELLOW : WHITE);

    DrawText("SCORES",
             (width - MeasureText("SCORES", 22)) / 2,
             453, 22,
             (selectedIndex == 1) ? YELLOW : WHITE);

    DrawText("EXIT",
             (width - MeasureText("EXIT", 22)) / 2,
             491, 22,
             (selectedIndex == 2) ? YELLOW : WHITE);
}


//==================================================
// SCORE SCREEN
//==================================================

void ShowScores(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawRectangle(10, 10, width - 20, height - 20, GRAY);

    DrawText("TOP SCORES",
             (width - MeasureText("TOP SCORES", 28)) / 2,
             70, 28, GOLD);

    DrawText("Player", 60, 135, 22, WHITE);
    DrawText("Score", width - 160, 135, 22, WHITE);

    for (int i = 0; i < MAX_SCORES; i++)
    {
        Color textColor = WHITE;

        switch (i)
        {
            case 0: textColor = GOLD; break;
            case 1: textColor = LIGHTGRAY; break;
            case 2: textColor = BROWN; break;
        }

        const char *rowLabel =
            TextFormat("%d. %s", i + 1, topScores[i].name);

        DrawText(rowLabel, 60, 180 + (i * 48),
                 24, textColor);

        DrawText(TextFormat("%d", topScores[i].score),
                 width - 160, 180 + (i * 48),
                 24, textColor);
    }
}


//==================================================
// GAME OVER
//==================================================

void GameOver(GameScreen *currentScreen)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float dt = GetFrameTime();

    if (menu.id != 0)
    {
        DrawTexture(menu, 0, 0, WHITE);
    }

    DrawRectangle(0, 0, width, height,
                  ColorAlpha(BLACK, 0.55f));


    if (qualifiesTop5 && !scoreSubmitted)
    {
        UpdateNameInput();
        DrawNamePrompt((int)score);

        if (IsKeyPressed(KEY_ENTER))
        {
            SubmitScore(inputName, (int)score);
            scoreSubmitted = 1;
        }

        return;
    }

    Rectangle retryButton = {
        (width - 220) / 2, 415, 220, 32
    };

    Rectangle menuButton = {
        (width - 220) / 2, 453, 220, 32
    };

    Vector2 mouse = GetMousePosition();

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    {
        goSelectedIndex = (goSelectedIndex + 1) % 2;
    }

    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        goSelectedIndex = (goSelectedIndex + 1) % 2;
    }

    if (CheckCollisionPointRec(mouse, retryButton))
    {
        goSelectedIndex = 0;
    }
    else if (CheckCollisionPointRec(mouse, menuButton))
    {
        goSelectedIndex = 1;
    }

    DrawText("GAME OVER",
             (width - MeasureText("GAME OVER", 44)) / 2,
             245, 44, YELLOW);

    DrawText(TextFormat("SCORE: %d", (int)score),
             (width - MeasureText(TextFormat("SCORE: %d", (int)score), 24)) / 2,
             310, 24, WHITE);

    float targetY = 415.0f + (goSelectedIndex * 38.0f);

    goSelectorY = Lerp(goSelectorY, targetY, 14.0f * dt);

    Rectangle selectorBar = {
        (width - 236) / 2, goSelectorY, 236, 32
    };

    DrawRectangleRec(selectorBar, ColorAlpha(BLACK, 0.78f));
    DrawRectangleLinesEx(selectorBar, 2.0f, YELLOW);

    DrawText("TRY AGAIN",
             (width - MeasureText("TRY AGAIN", 22)) / 2,
             420, 22, goSelectedIndex == 0 ? YELLOW : WHITE);

    DrawText("MAIN MENU",
             (width - MeasureText("MAIN MENU", 22)) / 2,
             458, 22, goSelectedIndex == 1 ? YELLOW : WHITE);

    // Navigation
    if (IsKeyPressed(KEY_ENTER) ||
        IsKeyPressed(KEY_SPACE) ||
        (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
         (CheckCollisionPointRec(mouse, retryButton) ||
          CheckCollisionPointRec(mouse, menuButton))))
    {
        if (goSelectedIndex == 0)
        {
            ResetNameInput();
            goSelectedIndex = 0;
            goSelectorY = 415.0f;

            *currentScreen = GAMEPLAY;
        }
        else
        {
            ResetNameInput();
            goSelectedIndex = 0;
            goSelectorY = 415.0f;

            *currentScreen = MENU;
        }
    }
}
