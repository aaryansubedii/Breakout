#include "effects.h"
#include "raylib.h"
#include <math.h>
#include <stdlib.h>

float shakeTimer = 0;
float shakeIntensity = 0;
float slowMotionTimer = 0;
float slowMotionScale = 1.0f;
EffectParticle effectParticles[MAX_EFFECT_PARTICLES];

void InitEffects() {
    shakeTimer = 0;
    shakeIntensity = 0;
    slowMotionTimer = 0;
    slowMotionScale = 1.0f;
    for (int i = 0; i < MAX_EFFECT_PARTICLES; i++) {
        effectParticles[i].active = 0;
    }
}

void TriggerShake(float intensity, float duration) {
    shakeIntensity = intensity;
    shakeTimer = duration;
}

void TriggerSlowMotion(float duration) {
    slowMotionTimer = duration;
    slowMotionScale = 0.15f;
}

Vector2 GetShakeOffset() {
    if (shakeTimer <= 0) return (Vector2){0, 0};
    float offsetX = (float)(rand() % (int)(shakeIntensity * 2 + 1)) - shakeIntensity;
    float offsetY = (float)(rand() % (int)(shakeIntensity * 2 + 1)) - shakeIntensity;
    return (Vector2){offsetX, offsetY};
}

void SpawnBrickParticles(float x, float y, Color color, int count) {
    int spawned = 0;
    for (int i = 0; i < MAX_EFFECT_PARTICLES && spawned < count; i++) {
        if (!effectParticles[i].active) {
            float angle = (float)(rand() % 360) * 3.14159f / 180.0f;
            float speed = (float)(rand() % 4 + 2);
            effectParticles[i].x = x;
            effectParticles[i].y = y;
            effectParticles[i].speedX = cosf(angle) * speed;
            effectParticles[i].speedY = sinf(angle) * speed;
            effectParticles[i].alpha = 1.0f;
            effectParticles[i].radius = (float)(rand() % 3 + 2);
            effectParticles[i].color = color;
            effectParticles[i].active = 1;
            spawned++;
        }
    }
}

void SpawnExplosionParticles(float x, float y, Color color) {
    for (int i = 0; i < MAX_EFFECT_PARTICLES; i++) {
        if (!effectParticles[i].active) {
            float angle = (float)(rand() % 360) * 3.14159f / 180.0f;
            float speed = (float)(rand() % 8 + 3);
            effectParticles[i].x = x;
            effectParticles[i].y = y;
            effectParticles[i].speedX = cosf(angle) * speed;
            effectParticles[i].speedY = sinf(angle) * speed;
            effectParticles[i].alpha = 1.0f;
            effectParticles[i].radius = (float)(rand() % 5 + 3);
            int colorChoice = rand() % 3;
            if (colorChoice == 0)      effectParticles[i].color = (Color){255, 200, 50, 255};
            else if (colorChoice == 1) effectParticles[i].color = (Color){255, 100, 20, 255};
            else                       effectParticles[i].color = (Color){255, 255, 200, 255};
            effectParticles[i].active = 1;
        }
    }
}

void UpdateEffects() {
    if (shakeTimer > 0) {
        shakeTimer -= GetFrameTime();
        if (shakeTimer < 0) shakeTimer = 0;
    }

    if (slowMotionTimer > 0) {
        slowMotionTimer -= GetFrameTime();
        if (slowMotionTimer <= 0) {
            slowMotionTimer = 0;
            slowMotionScale = 1.0f;
        } else if (slowMotionTimer < 0.5f) {
            slowMotionScale = 0.15f + (0.85f * (1.0f - slowMotionTimer / 0.5f));
        }
    }

    for (int i = 0; i < MAX_EFFECT_PARTICLES; i++) {
        if (effectParticles[i].active) {
            effectParticles[i].x += effectParticles[i].speedX * slowMotionScale;
            effectParticles[i].y += effectParticles[i].speedY * slowMotionScale;
            effectParticles[i].speedY += 0.1f * slowMotionScale;
            effectParticles[i].alpha -= 0.02f;
            if (effectParticles[i].alpha <= 0) {
                effectParticles[i].active = 0;
            }
        }
    }
}

void DrawEffects() {
    for (int i = 0; i < MAX_EFFECT_PARTICLES; i++) {
        if (effectParticles[i].active) {
            Color c = effectParticles[i].color;
            c.a = (unsigned char)(effectParticles[i].alpha * 255);
            DrawCircle(
                (int)effectParticles[i].x,
                (int)effectParticles[i].y,
                (int)effectParticles[i].radius,
                c
            );
        }
    }
}