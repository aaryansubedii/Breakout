#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib.h"

#define MAX_BG_PARTICLES 100

typedef struct {
    float x, y;
    float speedX, speedY;
    float radius;
    float alpha;
    Color color;
} BgParticle;

void InitBackground(int level);
void UpdateBackground(int level);
void DrawBackground(int level);

#endif