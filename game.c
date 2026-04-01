#include "game.h"
#include "ball.h"
#include "paddle.h"
#include "brick.h"
#include "background.h"
#include "effects.h"
#include "raylib.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

GameScreen currentScreen = SCREEN_MENU;
int score = 0;
int lives = 3;
int level = 1;
int highScore = 0;
float levelCompleteTimer = 0;

typedef struct {
    float x, y;
    float speedX, speedY;
    Color color;
} MenuBrick;

#define MAX_MENU_BRICKS 15
MenuBrick menuBricks[MAX_MENU_BRICKS];
Color menuColors[] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE, PINK, SKYBLUE, GOLD};

void InitMenuBricks() {
    for (int i = 0; i < MAX_MENU_BRICKS; i++) {
        menuBricks[i].x = (float)(rand() % 800);
        menuBricks[i].y = (float)(rand() % 600);
        menuBricks[i].speedX = (float)(rand() % 3 - 1) * 0.8f;
        menuBricks[i].speedY = (float)(rand() % 2 + 1) * 0.5f;
        menuBricks[i].color = menuColors[rand() % 9];
        menuBricks[i].color.a = 60;
    }
}

void UpdateMenuBricks() {
    for (int i = 0; i < MAX_MENU_BRICKS; i++) {
        menuBricks[i].x += menuBricks[i].speedX;
        menuBricks[i].y += menuBricks[i].speedY;
        if (menuBricks[i].y > 620) {
            menuBricks[i].y = -30;
            menuBricks[i].x = (float)(rand() % 800);
        }
        if (menuBricks[i].x < -80) menuBricks[i].x = 800;
        if (menuBricks[i].x > 800) menuBricks[i].x = -80;
    }
}

void DrawMenuBricks() {
    for (int i = 0; i < MAX_MENU_BRICKS; i++) {
        DrawRectangle((int)menuBricks[i].x, (int)menuBricks[i].y, 70, 25, menuBricks[i].color);
    }
}

void InitGame() {
    level = 1;
    score = 0;
    lives = 3;
    InitBall();
    InitPaddle();
    SetBrickLevel(level);
    InitBricks();
    InitBackground(level);
    InitEffects();
}

void UpdateGame() {
    if (currentScreen == SCREEN_MENU) {
        UpdateMenuBricks();
        if (IsKeyPressed(KEY_ENTER)) {
            InitGame();
            currentScreen = SCREEN_GAMEPLAY;
        }
    }
    else if (currentScreen == SCREEN_GAMEPLAY) {
        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
            currentScreen = SCREEN_PAUSED;
            return;
        }

        UpdateEffects();
        UpdateBackground(level);

        // paddle always moves at full speed
        paddle.x = (float)GetMouseX() - paddle.width / 2;
        if (paddle.x <= 0) paddle.x = 0;
        if (paddle.x + paddle.width >= 800) paddle.x = 800 - paddle.width;

        // ball moves at slow motion speed
        ball.trailX[ball.trailIndex] = ball.x;
        ball.trailY[ball.trailIndex] = ball.y;
        ball.trailIndex = (ball.trailIndex + 1) % TRAIL_LENGTH;

        ball.x += ball.speedX * slowMotionScale;
        ball.y += ball.speedY * slowMotionScale;

        if (ball.x - ball.radius <= 0) {
            ball.x = ball.radius;
            ball.speedX *= -1;
        }
        if (ball.x + ball.radius >= 800) {
            ball.x = 800 - ball.radius;
            ball.speedX *= -1;
        }
        if (ball.y - ball.radius <= 0) {
            ball.y = ball.radius;
            ball.speedY *= -1;
        }

        Rectangle paddleRect = {paddle.x, paddle.y, paddle.width, paddle.height};
        if (CheckCollisionCircleRec((Vector2){ball.x, ball.y}, ball.radius, paddleRect)) {
            ball.y = paddle.y - ball.radius;
            BallBouncePaddle(paddle.x, paddle.width);
        }

        for (int row = 0; row < BRICK_ROWS; row++) {
            for (int col = 0; col < BRICK_COLS; col++) {
                if (bricks[row][col].active) {
                    Rectangle brickRect = {
                        bricks[row][col].x,
                        bricks[row][col].y,
                        BRICK_WIDTH,
                        BRICK_HEIGHT
                    };
                    if (CheckCollisionCircleRec((Vector2){ball.x, ball.y}, ball.radius, brickRect)) {
                        ball.speedY *= -1;

                        if (bricks[row][col].type == BRICK_METAL) {
                            TriggerShake(3, 0.1f);
                            SpawnBrickParticles(
                                bricks[row][col].x + BRICK_WIDTH / 2,
                                bricks[row][col].y + BRICK_HEIGHT / 2,
                                LIGHTGRAY, 8
                            );
                        }
                        else if (bricks[row][col].type == BRICK_EXPLOSIVE) {
                            score += bricks[row][col].points;
                            bricks[row][col].active = 0;
                            ExplodeBrick(row, col);
                            SpawnExplosionParticles(
                                bricks[row][col].x + BRICK_WIDTH / 2,
                                bricks[row][col].y + BRICK_HEIGHT / 2,
                                ORANGE
                            );
                            TriggerShake(12, 0.5f);
                            TriggerSlowMotion(1.5f);
                        }
                        else if (bricks[row][col].type == BRICK_TOUGH) {
                            bricks[row][col].hitsLeft--;
                            if (bricks[row][col].hitsLeft <= 0) {
                                bricks[row][col].active = 0;
                                score += bricks[row][col].points;
                                SpawnBrickParticles(
                                    bricks[row][col].x + BRICK_WIDTH / 2,
                                    bricks[row][col].y + BRICK_HEIGHT / 2,
                                    bricks[row][col].color, 20
                                );
                                TriggerShake(5, 0.2f);
                            } else {
                                bricks[row][col].cracked = 1;
                                TriggerShake(3, 0.1f);
                                SpawnBrickParticles(
                                    bricks[row][col].x + BRICK_WIDTH / 2,
                                    bricks[row][col].y + BRICK_HEIGHT / 2,
                                    GRAY, 10
                                );
                            }
                        }
                        else if (bricks[row][col].type == BRICK_GLOWING) {
                            bricks[row][col].active = 0;
                            score += bricks[row][col].points;
                            if (lives < 5) lives++;
                            SpawnBrickParticles(
                                bricks[row][col].x + BRICK_WIDTH / 2,
                                bricks[row][col].y + BRICK_HEIGHT / 2,
                                YELLOW, 25
                            );
                            TriggerShake(4, 0.2f);
                        }
                        else {
                            bricks[row][col].active = 0;
                            score += bricks[row][col].points;
                            SpawnBrickParticles(
                                bricks[row][col].x + BRICK_WIDTH / 2,
                                bricks[row][col].y + BRICK_HEIGHT / 2,
                                bricks[row][col].color, 12
                            );
                        }
                    }
                }
            }
        }

        if (ball.y + ball.radius >= 600) {
            lives--;
            TriggerShake(10, 0.4f);
            if (lives <= 0) {
                if (score > highScore) highScore = score;
                currentScreen = SCREEN_GAMEOVER;
            } else {
                ResetBall();
            }
        }

        if (AllBricksCleared()) {
            level++;
            if (level > 5) {
                if (score > highScore) highScore = score;
                currentScreen = SCREEN_WIN;
            } else {
                levelCompleteTimer = 3.0f;
                currentScreen = SCREEN_LEVELCOMPLETE;
            }
        }
    }
    else if (currentScreen == SCREEN_LEVELCOMPLETE) {
        levelCompleteTimer -= GetFrameTime();
        UpdateBackground(level);
        UpdateEffects();
        if (levelCompleteTimer <= 0) {
            SetBrickLevel(level);
            InitBricks();
            ResetBall();
            InitBackground(level);
            InitEffects();
            ball.speed *= 1.2f;
            ball.speedX *= 1.2f;
            ball.speedY *= 1.2f;
            currentScreen = SCREEN_GAMEPLAY;
        }
    }
    else if (currentScreen == SCREEN_PAUSED) {
        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ENTER)) {
            currentScreen = SCREEN_GAMEPLAY;
        }
        if (IsKeyPressed(KEY_Q)) {
            InitGame();
            currentScreen = SCREEN_MENU;
        }
    }
    else if (currentScreen == SCREEN_GAMEOVER) {
        if (IsKeyPressed(KEY_ENTER)) {
            currentScreen = SCREEN_MENU;
        }
    }
    else if (currentScreen == SCREEN_WIN) {
        if (IsKeyPressed(KEY_ENTER)) {
            currentScreen = SCREEN_MENU;
        }
    }
}

void DrawGame() {
    char text[50];
    Vector2 shake = GetShakeOffset();

    if (currentScreen == SCREEN_MENU) {
        ClearBackground(BLACK);
        DrawMenuBricks();
        DrawText("BREAKOUT!", 250, 200, 60, YELLOW);
        DrawText("Press ENTER to play", 255, 300, 25, WHITE);
        DrawText("Move mouse to control paddle", 220, 340, 20, GRAY);
        DrawText("M = Metal (unbreakable)", 280, 390, 18, LIGHTGRAY);
        DrawText("! = Explosive (destroys neighbours)", 240, 415, 18, ORANGE);
        DrawText("P = Power-up (grants extra life)", 250, 440, 18, YELLOW);
        DrawText("Cracked = Tough (needs 2 hits)", 255, 465, 18, (Color){100, 100, 200, 255});
        if (highScore > 0) {
            sprintf(text, "HIGH SCORE: %d", highScore);
            DrawText(text, 290, 510, 20, GOLD);
        }
    }
    else if (currentScreen == SCREEN_GAMEPLAY) {
        DrawBackground(level);

        BeginMode2D((Camera2D){
            .offset = (Vector2){shake.x, shake.y},
            .target = (Vector2){0, 0},
            .rotation = 0,
            .zoom = 1.0f
        });

        DrawBricks();
        DrawPaddle();
        DrawBall();
        DrawEffects();

        EndMode2D();

        sprintf(text, "SCORE: %d", score);
        DrawText(text, 10, 10, 20, WHITE);

        sprintf(text, "LIVES: %d", lives);
        DrawText(text, 350, 10, 20, WHITE);

        sprintf(text, "LEVEL: %d / 5", level);
        DrawText(text, 670, 10, 20, WHITE);

        DrawRectangle(5, 520, 200, 75, (Color){0, 0, 0, 150});
        DrawRectangleLines(5, 520, 200, 75, (Color){255, 255, 255, 40});
        DrawText("M = Unbreakable", 12, 525, 13, LIGHTGRAY);
        DrawText("! = Explosive blast", 12, 541, 13, ORANGE);
        DrawText("P = Extra life", 12, 557, 13, YELLOW);
        DrawText("Cracked = Needs 2 hits", 12, 573, 13, (Color){150, 150, 255, 255});
        DrawText("P / ESC = Pause", 620, 580, 13, (Color){255, 255, 255, 100});

        
    }
    else if (currentScreen == SCREEN_LEVELCOMPLETE) {
        DrawBackground(level);
        DrawEffects();
        DrawRectangle(0, 0, 800, 600, (Color){0, 0, 0, 150});

        sprintf(text, "LEVEL %d COMPLETE!", level - 1);
        DrawText(text, 400 - MeasureText(text, 50) / 2, 200, 50, YELLOW);

        sprintf(text, "Score: %d", score);
        DrawText(text, 400 - MeasureText(text, 25) / 2, 270, 25, WHITE);

        int countdown = (int)ceilf(levelCompleteTimer);
        sprintf(text, "Level %d starting in %d...", level, countdown);
        DrawText(text, 400 - MeasureText(text, 25) / 2, 330, 25, (Color){100, 255, 100, 255});
    }
    else if (currentScreen == SCREEN_PAUSED) {
        DrawBackground(level);
        DrawBricks();
        DrawPaddle();
        DrawBall();
        DrawRectangle(0, 0, 800, 600, (Color){0, 0, 0, 160});
        DrawText("PAUSED", 310, 200, 60, WHITE);
        DrawText("Press P or ENTER to resume", 220, 290, 22, GRAY);
        DrawText("Press Q to quit to menu", 250, 325, 22, GRAY);
    }
    else if (currentScreen == SCREEN_GAMEOVER) {
        ClearBackground(BLACK);
        DrawText("GAME OVER!", 250, 200, 60, RED);
        sprintf(text, "Final Score: %d", score);
        DrawText(text, 300, 290, 30, WHITE);
        sprintf(text, "High Score: %d", highScore);
        DrawText(text, 300, 330, 25, GOLD);
        DrawText("Press ENTER to return to menu", 195, 390, 20, GRAY);
    }
    else if (currentScreen == SCREEN_WIN) {
        ClearBackground(BLACK);
        DrawText("YOU WIN!", 270, 200, 60, YELLOW);
        sprintf(text, "Final Score: %d", score);
        DrawText(text, 300, 290, 30, WHITE);
        sprintf(text, "High Score: %d", highScore);
        DrawText(text, 300, 330, 25, GOLD);
        DrawText("Press ENTER to return to menu", 195, 390, 20, GRAY);
    }
}