#include "raylib.h"

int main()
{
    InitWindow(800, 500, "My First GUI Window");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(DARKBLUE);

        DrawText("Hello! My First Raylib Window", 180, 220, 25, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}