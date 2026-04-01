#include "paddle.h"
#include "raylib.h"

Paddle paddle;

void InitPaddle() {
    paddle.x = 350;
    paddle.y = 550;
    paddle.width = 100;
    paddle.height = 15;
    paddle.speed = 6;
    paddle.color = WHITE;
}

void UpdatePaddle() {
    paddle.x = (float)GetMouseX() - paddle.width / 2;

    if (paddle.x <= 0) paddle.x = 0;
    if (paddle.x + paddle.width >= 800) paddle.x = 800 - paddle.width;
}

void DrawPaddle() {
    DrawRectangle((int)paddle.x, (int)paddle.y, (int)paddle.width, (int)paddle.height, paddle.color);
}