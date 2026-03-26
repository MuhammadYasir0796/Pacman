#include <raylib.h>

int main() 
{
    InitWindow(1280,720,"PACMAN");
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("PACMAN BY MUAZ and YASIR",20,20,20,BLACK);
        EndDrawing();
    }
    
    CloseWindow();
}