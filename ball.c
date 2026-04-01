#include "ball.h"
#include "raylib.h"
#include <math.h>

Ball ball;

void InitBall() {
    ball.x = 400;
    ball.y = 500;
    ball.speed = 5;
    ball.speedX = 4;
    ball.speedY = -4;
    ball.radius = 8;
    ball.color = WHITE;
    ball.active = 1;
    ball.trailIndex = 0;
    for (int i = 0; i < TRAIL_LENGTH; i++) {
        ball.trailX[i] = ball.x;
        ball.trailY[i] = ball.y;
    }
}

void ResetBall() {
    ball.x = 400;
    ball.y = 500;
    ball.speedX = 4;
    ball.speedY = -4;
    ball.active = 1;
    ball.trailIndex = 0;
    for (int i = 0; i < TRAIL_LENGTH; i++) {
        ball.trailX[i] = ball.x;
        ball.trailY[i] = ball.y;
    }
}

void BallBouncePaddle(float paddleX, float paddleWidth) {
    float hitPoint = (ball.x - paddleX) / paddleWidth;
    float angle = (hitPoint - 0.5f) * 2.0f;
    ball.speedX = ball.speed * angle * 1.5f;
    ball.speedY = -ball.speed;
}

void UpdateBall() {
    if (!ball.active) return;

    ball.trailX[ball.trailIndex] = ball.x;
    ball.trailY[ball.trailIndex] = ball.y;
    ball.trailIndex = (ball.trailIndex + 1) % TRAIL_LENGTH;

    ball.x += ball.speedX;
    ball.y += ball.speedY;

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
}

void DrawBall() {
    if (!ball.active) return;

    for (int i = 0; i < TRAIL_LENGTH; i++) {
        float alpha = (float)i / TRAIL_LENGTH;
        Color trailColor = WHITE;
        trailColor.a = (unsigned char)(alpha * 150);
        int radius = (int)(alpha * ball.radius);
        if (radius < 1) radius = 1;
        DrawCircle((int)ball.trailX[i], (int)ball.trailY[i], radius, trailColor);
    }

    DrawCircle((int)ball.x, (int)ball.y, (int)ball.radius, ball.color);
}