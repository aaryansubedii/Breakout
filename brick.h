#ifndef BRICK_H
#define BRICK_H

#include "raylib.h"

#define BRICK_ROWS 6
#define BRICK_COLS 10
#define BRICK_WIDTH 70
#define BRICK_HEIGHT 25
#define BRICK_PADDING 5
#define BRICK_OFFSET_X 35
#define BRICK_OFFSET_Y 60

typedef enum {
    BRICK_NORMAL,
    BRICK_TOUGH,
    BRICK_METAL,
    BRICK_EXPLOSIVE,
    BRICK_GLOWING
} BrickType;

typedef struct {
    float x, y;
    int active;
    Color color;
    int points;
    BrickType type;
    int hitsLeft;
    float pulseTimer;
    int cracked;
} Brick;

extern Brick bricks[BRICK_ROWS][BRICK_COLS];

void InitBricks();
void SetBrickLevel(int level);
void DrawBricks();
void DrawSingleBrick(Brick *b);
int AllBricksCleared();
void ExplodeBrick(int row, int col);

#endif