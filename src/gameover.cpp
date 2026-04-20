#include "../includes/GameOver.h"

GameOver::GameOver(bool _win,int _totalPowerPellets, int _totalPellets,int _powerpelletsGained, int _pelletsGained, int _timeInSeconds, int _scoreObtained){
    win=_win;
    totalPowerPellets=_totalPowerPellets;
    totalPellets=_totalPellets;
    powerpelletsGained=_powerpelletsGained;
    pelletsGained=_pelletsGained;
    timeInSeconds=_timeInSeconds;
    scoreObtained=_scoreObtained;

    gameover_texture=LoadTexture("./assets/game_over.png");
    win_texture=LoadTexture("./assets/YOU_WIN.png");
    total_power_pellets=LoadTexture("./assets/total_power_pellet.png");
    total_pellets=LoadTexture("./assets/total_pellets.png");
    you_gained=LoadTexture("./assets/you_gained.png");
    Green_main_menu=LoadTexture("./assets/Green_main_menu.png");
    green_playagain=LoadTexture("./assets/green_playagain.png");
    PLAY_AGAIN=LoadTexture("./assets/PLAY_AGAIN.png");
    red_main_menu=LoadTexture("./assets/red_main_menu.png");
    score=LoadTexture("./assets/Score.png");
    time=LoadTexture("./assets/time.png");

    clickPlayAgain=false;
    clickMainMenu=false;
}

void GameOver::gameOver(){
    Rectangle mainMenu={(float)200,(float)600,(float)Green_main_menu.width*0.15f,(float)Green_main_menu.height*0.15f};
    Rectangle playAgain={(float)750,(float)600,(float)green_playagain.width*0.15f,(float)green_playagain.height*0.15f};

    Vector2 mouse=GetMousePosition();
    SetMouseCursor(MOUSE_CURSOR_ARROW);

    bool is_mouse_hover_mainmenu=CheckCollisionPointRec(mouse,mainMenu);
    bool is_mouse_hover_playAgain=CheckCollisionPointRec(mouse,playAgain);
    if(is_mouse_hover_mainmenu || is_mouse_hover_playAgain) SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);

    if(is_mouse_hover_mainmenu && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        clickMainMenu=true;
        return;
    }
    if(is_mouse_hover_playAgain && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        clickPlayAgain=true;
        return;
    }

    BeginDrawing();

        ClearBackground(BLACK);
        if(win){
            DrawTextureEx(win_texture,(Vector2){500,0,},0.0f,1.0f,WHITE);
        }else{
            DrawTextureEx(gameover_texture,(Vector2){350,-50,},0.0f,2.0f,WHITE);
        }
        DrawTextureEx(score,(Vector2){250,150,},0.0f,0.1f,WHITE);
        DrawTextureEx(total_pellets,(Vector2){250,220,},0.0f,0.1f,WHITE);
        DrawTextureEx(you_gained,(Vector2){250,290,},0.0f,0.1f,WHITE);
        DrawTextureEx(total_power_pellets,(Vector2){250,360,},0.0f,0.1f,WHITE);
        DrawTextureEx(you_gained,(Vector2){250,430,},0.0f,0.1f,WHITE);
        DrawTextureEx(time,(Vector2){250,500,},0.0f,0.1f,WHITE);

        DrawText(std::to_string(scoreObtained).c_str(),850,150,35,WHITE);
        DrawText(std::to_string(totalPellets).c_str(),850,220,35,WHITE);
        DrawText(std::to_string(pelletsGained).c_str(),850,290,35,WHITE);
        DrawText(std::to_string(totalPowerPellets).c_str(),850,360,35,WHITE);
        DrawText(std::to_string(powerpelletsGained).c_str(),850,430,35,WHITE);
        DrawText(std::to_string(timeInSeconds).c_str(),850,500,35,WHITE);

        if(is_mouse_hover_mainmenu) DrawTextureEx(red_main_menu,(Vector2){200,600},0.0f,0.15f,WHITE);
        else DrawTextureEx(Green_main_menu,(Vector2){200,600},0.0f,0.15f,WHITE);
        if (is_mouse_hover_playAgain) DrawTextureEx(PLAY_AGAIN,(Vector2){750,600},0.0f,0.15f,WHITE);
        else DrawTextureEx(green_playagain,(Vector2){750,600},0.0f,0.15f,WHITE);
    EndDrawing();
}