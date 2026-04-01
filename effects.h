#ifndef EFFECTS_H
#define EFFECTS_H

#include "raylib.h"

#define MAX_EFFECT_PARTICLES 300

typedef struct {
    float x, y;
    float speedX, speedY;
    float alpha;
    float radius;
    Color color;
    int active;
} EffectParticle;

extern float shakeTimer;
extern float shakeIntensity;
extern float slowMotionTimer;
extern float slowMotionScale;
extern EffectParticle effectParticles[MAX_EFFECT_PARTICLES];

void InitEffects();
void UpdateEffects();
void DrawEffects();
void TriggerShake(float intensity, float duration);
void TriggerSlowMotion(float duration);
void SpawnBrickParticles(float x, float y, Color color, int count);
void SpawnExplosionParticles(float x, float y, Color color);
Vector2 GetShakeOffset();

#endif