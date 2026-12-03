#include "raylib.h"

int main() {
    InitWindow(600, 600, "8-Puzzle");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Raylib funciona", 180, 280, 30, DARKGRAY);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
