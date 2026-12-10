#ifndef MENU_H
#define MENU_H

#include "gamescreen.h"

#define NAME_LENGTH 19

extern char inputName[NAME_LENGTH + 1];
extern int inputNameLen;
extern int qualifiesTop5;
extern int scoreSubmitted;

typedef struct {
    char name[20];
    int score;
} PlayerScore;

extern PlayerScore topScores[5];

int QualifiesForTop5(int finalScore);
void ResetNameInput(void);
void UpdateNameInput(void);
void DrawNamePrompt(int finalScore);
void SubmitScore(const char *playerName, int newScore);

void UpdateMenu(GameScreen *currentScreen);
void DrawMenu(void);
void ShowScores(void);
void GameOver(GameScreen *currentScreen);

void InitMenu(void);
void UnloadMenu(void);

void LoadScores(void);
void SaveScores(void);

#endif
