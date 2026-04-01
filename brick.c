#include "brick.h"
#include "raylib.h"
#include <math.h>

Brick bricks[BRICK_ROWS][BRICK_COLS];

Color levelColors[5][BRICK_ROWS] = {
    {(Color){150, 220, 255, 255}, (Color){180, 240, 200, 255},
     (Color){255, 240, 180, 255}, (Color){255, 200, 180, 255},
     (Color){220, 180, 255, 255}, (Color){180, 210, 255, 255}},
    {(Color){255, 100, 80, 255}, (Color){255, 140, 60, 255},
     (Color){255, 180, 80, 255}, (Color){220, 120, 60, 255},
     (Color){255, 100, 120, 255}, (Color){200, 80, 60, 255}},
    {(Color){0, 255, 255, 255}, (Color){0, 200, 255, 255},
     (Color){100, 255, 200, 255}, (Color){0, 180, 255, 255},
     (Color){50, 255, 255, 255}, (Color){0, 220, 200, 255}},
    {(Color){255, 50, 50, 255}, (Color){255, 80, 30, 255},
     (Color){220, 30, 30, 255}, (Color){255, 100, 50, 255},
     (Color){200, 20, 20, 255}, (Color){255, 60, 40, 255}},
    {(Color){200, 50, 255, 255}, (Color){180, 30, 220, 255},
     (Color){220, 80, 255, 255}, (Color){160, 20, 200, 255},
     (Color){240, 100, 255, 255}, (Color){200, 40, 240, 255}}
};

int currentLevel = 1;

void InitBricks() {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            bricks[row][col].x = BRICK_OFFSET_X + col * (BRICK_WIDTH + BRICK_PADDING);
            bricks[row][col].y = BRICK_OFFSET_Y + row * (BRICK_HEIGHT + BRICK_PADDING);
            bricks[row][col].active = 1;
            bricks[row][col].pulseTimer = (float)(row * 10 + col) * 0.1f;
            bricks[row][col].cracked = 0;

            if (row == 0 && (col == 2 || col == 5 || col == 8)) {
                bricks[row][col].type = BRICK_METAL;
                bricks[row][col].hitsLeft = 999;
                bricks[row][col].color = (Color){180, 180, 180, 255};
                bricks[row][col].points = 0;
            }
            else if (row == 1 && (col == 1 || col == 4 || col == 7)) {
                bricks[row][col].type = BRICK_EXPLOSIVE;
                bricks[row][col].hitsLeft = 1;
                bricks[row][col].color = (Color){255, 120, 0, 255};
                bricks[row][col].points = 100;
            }
            else if (row == 2 && (col == 3 || col == 6)) {
                bricks[row][col].type = BRICK_GLOWING;
                bricks[row][col].hitsLeft = 1;
                bricks[row][col].color = (Color){255, 255, 100, 255};
                bricks[row][col].points = 150;
            }
            else if (row == 3 && col % 3 == 0) {
                bricks[row][col].type = BRICK_TOUGH;
                bricks[row][col].hitsLeft = 2;
                bricks[row][col].color = (Color){100, 100, 200, 255};
                bricks[row][col].points = 80;
            }
            else {
                bricks[row][col].type = BRICK_NORMAL;
                bricks[row][col].hitsLeft = 1;
                bricks[row][col].color = levelColors[currentLevel - 1][row];
                bricks[row][col].points = 10 * (BRICK_ROWS - row);
            }
        }
    }
}

void SetBrickLevel(int level) {
    currentLevel = level;
}

void ExplodeBrick(int row, int col) {
    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = col - 1; c <= col + 1; c++) {
            if (r >= 0 && r < BRICK_ROWS && c >= 0 && c < BRICK_COLS) {
                if (bricks[r][c].active && bricks[r][c].type != BRICK_METAL) {
                    bricks[r][c].active = 0;
                }
            }
        }
    }
}

void DrawSingleBrick(Brick *b) {
    if (!b->active) return;

    b->pulseTimer += 0.05f;

    if (b->type == BRICK_METAL) {
        DrawRectangle((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, (Color){160, 160, 160, 255});
        DrawRectangle((int)b->x + 2, (int)b->y + 2, BRICK_WIDTH - 4, 6, (Color){220, 220, 220, 255});
        DrawRectangleLines((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, (Color){100, 100, 100, 255});
        DrawText("M", (int)b->x + BRICK_WIDTH/2 - 5, (int)b->y + BRICK_HEIGHT/2 - 7, 14, (Color){80, 80, 80, 255});
    }
    else if (b->type == BRICK_EXPLOSIVE) {
        float pulse = sinf(b->pulseTimer * 3) * 0.5f + 0.5f;
        Color glowColor = (Color){255, 120, 0, (unsigned char)(pulse * 200 + 55)};
        DrawRectangle((int)b->x - 2, (int)b->y - 2, BRICK_WIDTH + 4, BRICK_HEIGHT + 4, (Color){255, 60, 0, 80});
        DrawRectangle((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, glowColor);
        DrawRectangleLines((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, (Color){255, 200, 0, 255});
        DrawText("!", (int)b->x + BRICK_WIDTH/2 - 4, (int)b->y + BRICK_HEIGHT/2 - 7, 14, WHITE);
    }
    else if (b->type == BRICK_GLOWING) {
        float pulse = sinf(b->pulseTimer * 2) * 0.5f + 0.5f;
        Color glowColor = (Color){255, 255, 100, (unsigned char)(pulse * 150 + 100)};
        DrawRectangle((int)b->x - 3, (int)b->y - 3, BRICK_WIDTH + 6, BRICK_HEIGHT + 6, (Color){255, 255, 0, 50});
        DrawRectangle((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, glowColor);
        DrawRectangleLines((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, WHITE);
        DrawText("P", (int)b->x + BRICK_WIDTH/2 - 5, (int)b->y + BRICK_HEIGHT/2 - 7, 14, (Color){100, 50, 0, 255});
    }
    else if (b->type == BRICK_TOUGH) {
        DrawRectangle((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, b->color);
        DrawRectangleLines((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, WHITE);
        if (b->cracked) {
            DrawLine((int)b->x + 10, (int)b->y + 5, (int)b->x + 25, (int)b->y + 20, BLACK);
            DrawLine((int)b->x + 25, (int)b->y + 20, (int)b->x + 35, (int)b->y + 10, BLACK);
            DrawLine((int)b->x + 40, (int)b->y + 8, (int)b->x + 50, (int)b->y + 22, BLACK);
            DrawText("2", (int)b->x + BRICK_WIDTH/2 - 5, (int)b->y + BRICK_HEIGHT/2 - 7, 14, WHITE);
        }
    }
    else {
        DrawRectangle((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, b->color);
        DrawRectangle((int)b->x + 2, (int)b->y + 2, BRICK_WIDTH - 4, 5, (Color){255, 255, 255, 60});
        DrawRectangleLines((int)b->x, (int)b->y, BRICK_WIDTH, BRICK_HEIGHT, (Color){0, 0, 0, 80});
    }
}

void DrawBricks() {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            DrawSingleBrick(&bricks[row][col]);
        }
    }
}

int AllBricksCleared() {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            if (bricks[row][col].active && bricks[row][col].type != BRICK_METAL) return 0;
        }
    }
    return 1;
}