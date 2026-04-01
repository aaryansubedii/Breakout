#ifndef GAME_H
#define GAME_H

typedef enum {
    SCREEN_MENU,
    SCREEN_GAMEPLAY,
    SCREEN_LEVELCOMPLETE,
    SCREEN_PAUSED,
    SCREEN_GAMEOVER,
    SCREEN_WIN
} GameScreen;

extern GameScreen currentScreen;
extern int score;
extern int lives;
extern int level;
extern int highScore;
extern float levelCompleteTimer;

void InitGame();
void UpdateGame();
void DrawGame();

#endif