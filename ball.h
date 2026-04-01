#ifndef BALL_H
#define BALL_H

#include "raylib.h"

#define TRAIL_LENGTH 20

typedef struct {
    float x, y;
    float speedX, speedY;
    float radius;
    float speed;
    Color color;
    int active;
    float trailX[TRAIL_LENGTH];
    float trailY[TRAIL_LENGTH];
    int trailIndex;
} Ball;

extern Ball ball;

void InitBall();
void UpdateBall();
void DrawBall();
void ResetBall();
void BallBouncePaddle(float paddleX, float paddleWidth);

#endif