#ifndef PADDLE_H
#define PADDLE_H

#include "raylib.h"

typedef struct {
    float x, y;
    float width, height;
    float speed;
    Color color;
} Paddle;

extern Paddle paddle;

void InitPaddle();
void UpdatePaddle();
void DrawPaddle();

#endif