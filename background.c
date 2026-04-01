#include "background.h"
#include "raylib.h"
#include <stdlib.h>
#include <math.h>

BgParticle bgParticles[MAX_BG_PARTICLES];
float bgTimer = 0;

void InitBackground(int level) {
    bgTimer = 0;
    for (int i = 0; i < MAX_BG_PARTICLES; i++) {
        bgParticles[i].x = (float)(rand() % 800);
        bgParticles[i].y = (float)(rand() % 600);
        bgParticles[i].radius = (float)(rand() % 3 + 1);
        bgParticles[i].alpha = (float)(rand() % 100) / 100.0f;

        if (level == 1) {
            bgParticles[i].speedX = 0;
            bgParticles[i].speedY = -(float)(rand() % 100 + 20) / 100.0f;
            bgParticles[i].color = (Color){200, 220, 255, 255};
        }
        else if (level == 2) {
            bgParticles[i].speedX = (float)(rand() % 50) / 100.0f;
            bgParticles[i].speedY = -(float)(rand() % 100 + 30) / 100.0f;
            bgParticles[i].color = (Color){255, 180, 100, 255};
        }
        else if (level == 3) {
            bgParticles[i].speedX = (float)(rand() % 100 - 50) / 100.0f;
            bgParticles[i].speedY = -(float)(rand() % 150 + 50) / 100.0f;
            bgParticles[i].color = (Color){100, 200, 255, 255};
        }
        else if (level == 4) {
            bgParticles[i].speedX = (float)(rand() % 200 - 100) / 100.0f;
            bgParticles[i].speedY = -(float)(rand() % 200 + 50) / 100.0f;
            bgParticles[i].color = (Color){255, 80, 50, 255};
        }
        else if (level == 5) {
            bgParticles[i].speedX = (float)(rand() % 300 - 150) / 100.0f;
            bgParticles[i].speedY = -(float)(rand() % 300 + 100) / 100.0f;
            bgParticles[i].color = (Color){200, 50, 255, 255};
        }
    }
}

void UpdateBackground(int level) {
    bgTimer += 0.02f;

    for (int i = 0; i < MAX_BG_PARTICLES; i++) {
        bgParticles[i].x += bgParticles[i].speedX;
        bgParticles[i].y += bgParticles[i].speedY;
        bgParticles[i].alpha -= 0.003f;

        if (bgParticles[i].alpha <= 0 || bgParticles[i].y < 0) {
            bgParticles[i].x = (float)(rand() % 800);
            bgParticles[i].y = 600;
            bgParticles[i].alpha = (float)(rand() % 100) / 100.0f;
        }
    }
}

void DrawBackground(int level) {
    if (level == 1) {
        ClearBackground((Color){20, 30, 80, 255});
        for (int i = 0; i < 5; i++) {
            float x = (bgTimer * 30 + i * 160) - fmodf(bgTimer * 30, 800);
            DrawEllipse((int)x, 100 + i * 30, 60, 20, (Color){180, 200, 255, 40});
        }
    }
    else if (level == 2) {
        ClearBackground((Color){60, 20, 40, 255});
        for (int i = 0; i < 6; i++) {
            float x = fmodf(bgTimer * 40 + i * 140, 900) - 50;
            DrawEllipse((int)x, 80 + i * 20, 70, 25, (Color){255, 140, 60, 35});
        }
        for (int i = 0; i < 3; i++) {
            float x = fmodf(bgTimer * 20 + i * 300, 800);
            DrawLineEx((Vector2){x, 0}, (Vector2){x + 50, 600}, 1, (Color){255, 180, 100, 30});
        }
    }
    else if (level == 3) {
        ClearBackground((Color){10, 10, 40, 255});
        for (int i = 0; i < 8; i++) {
            float x = fmodf(bgTimer * 60 + i * 100, 800);
            DrawLineEx((Vector2){x, 0}, (Vector2){x, 600}, 1, (Color){0, 200, 255, 25});
        }
        for (int i = 0; i < 6; i++) {
            float y = fmodf(bgTimer * 40 + i * 100, 600);
            DrawLineEx((Vector2){0, y}, (Vector2){800, y}, 1, (Color){0, 200, 255, 20});
        }
        if ((int)(bgTimer * 10) % 20 == 0) {
            DrawLineEx(
                (Vector2){(float)(rand() % 800), 0},
                (Vector2){(float)(rand() % 800), 600},
                2,
                (Color){255, 255, 255, 60}
            );
        }
    }
    else if (level == 4) {
        ClearBackground((Color){30, 5, 5, 255});
        for (int i = 0; i < 5; i++) {
            float pulse = sinf(bgTimer * 3 + i) * 0.5f + 0.5f;
            int alpha = (int)(pulse * 60);
            DrawRectangle(0, 500 + i * 20, 800, 25, (Color){255, 60, 0, (unsigned char)alpha});
        }
        for (int i = 0; i < 4; i++) {
            float x = fmodf(bgTimer * 80 + i * 200, 900) - 50;
            DrawLineEx((Vector2){x, 0}, (Vector2){x - 30, 600}, 2, (Color){255, 50, 0, 40});
        }
        float pulse = sinf(bgTimer * 2) * 0.5f + 0.5f;
        DrawRectangle(0, 0, 800, 600, (Color){255, 0, 0, (unsigned char)(pulse * 15)});
    }
    else if (level == 5) {
        ClearBackground((Color){5, 0, 15, 255});
        float pulse = sinf(bgTimer * 4) * 0.5f + 0.5f;
        DrawCircleGradient(400, 300, 300, (Color){100, 0, 200, (unsigned char)(pulse * 40)}, (Color){0, 0, 0, 0});
        for (int i = 0; i < 8; i++) {
            float angle = bgTimer * 0.5f + i * (3.14159f / 4);
            float x = 400 + cosf(angle) * 250;
            float y = 300 + sinf(angle) * 200;
            DrawLineEx((Vector2){400, 300}, (Vector2){x, y}, 1, (Color){180, 0, 255, 30});
        }
        for (int i = 0; i < 6; i++) {
            float x = fmodf(bgTimer * 100 + i * 140, 900) - 50;
            DrawLineEx((Vector2){x, 0}, (Vector2){x + 20, 600}, 2, (Color){200, 50, 255, 50});
        }
        DrawRectangle(0, 0, 800, 600, (Color){50, 0, 100, (unsigned char)(pulse * 20)});
    }

    for (int i = 0; i < MAX_BG_PARTICLES; i++) {
        Color c = bgParticles[i].color;
        c.a = (unsigned char)(bgParticles[i].alpha * 180);
        DrawCircle((int)bgParticles[i].x, (int)bgParticles[i].y, (int)bgParticles[i].radius, c);
    }
}