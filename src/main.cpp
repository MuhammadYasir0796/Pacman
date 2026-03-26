#include <raylib.h>

int main() 
{
    InitWindow(1280,720,"PACMAN");
    SetTargetFPS(60);

    int ballX=640;
    int ballY=360;
    int radius=20;
    Color green={20,160,133,255};
    while (!WindowShouldClose())
    {
        if(IsKeyDown(KEY_W) && (ballY - radius) > 0) ballY-=3;
        if(IsKeyDown(KEY_S) && (ballY + radius) < 720) ballY+=3;
        if(IsKeyDown(KEY_A) && (ballX - radius) > 0) ballX-=3;
        if(IsKeyDown(KEY_D) && (ballX + radius) < 1280) ballX+=3;
        
        BeginDrawing();
        ClearBackground(green);
        DrawText("PACMAN BY MUAZ and YASIR",20,20,20,BLACK);
        DrawCircle(ballX,ballY,radius,BLACK);
        EndDrawing();
    }
    
    CloseWindow();
}