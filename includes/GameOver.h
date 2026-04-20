#pragma once
#include "raylib.h"
#include <vector>
#include <iostream>

class GameOver{
    public:

    bool clickMainMenu;
    bool clickPlayAgain;
    bool win;

    Texture2D gameover_texture;
    Texture2D win_texture;
    Texture2D total_power_pellets;
    Texture2D total_pellets;
    Texture2D you_gained;
    Texture2D Green_main_menu;
    Texture2D green_playagain;
    Texture2D PLAY_AGAIN;
    Texture2D red_main_menu;
    Texture2D score;
    Texture2D time;

    int totalPowerPellets;
    int totalPellets;
    int powerpelletsGained;
    int pelletsGained;
    int timeInSeconds;
    int scoreObtained;

    void gameOver();

    GameOver(bool _win,int _totalPowerPellets, int _totalPellets,int _powerpelletsGained, int _pelletsGained, int _timeInSeconds, int _scoreObtained);
};
