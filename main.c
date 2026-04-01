#include "raylib.h"
#include "game.h"
#include "effects.h"

extern void InitMenuBricks();

int main() {
    InitWindow(800, 600, "Breakout!");
    SetTargetFPS(60);
    HideCursor();

    InitMenuBricks();
    InitGame();

    while (!WindowShouldClose()) {
        UpdateGame();

        BeginDrawing();
        DrawGame();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}