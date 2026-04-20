#pragma once
#include "raylib.h"
#include <vector>
#include <iostream>
#include <algorithm>
#include <climits>
#include <math.h>

#define CYAN (Color){ 0, 255, 255, 255 }

enum class Level{
    LEVEL1,
    LEVEL2,
    LEVEL3
};

enum class Tile{
    EMPTY,
    WALL,
    PELLET,
    POWER_PELLET,
    GHOST_DOOR,
    PACMAN,
    BLINKY,
    PINKY,
    INKY,
    CLYDE
};

enum class GhostMode{
    CHASE,
    SCATTER,
    FRIGHTENED
};

struct Ghost {
    int row, col;

    int homeRow, homeCol;
    int spawnRow, spawnCol;

    int prevRow, prevCol;

    Tile type;
    Tile underTile = Tile::EMPTY; 
    GhostMode mode = GhostMode::CHASE;

    float moveTimer = 0;
    float moveDelay = 0.3f;

    bool inHouse = true;
    bool exiting = false;   // ✅ NEW FIX

    float exitTimer = 0;
};

class Game {
public:
    bool gameOver;
    Level currentLevel;
    float modeTimer=0.0f;
    std::vector<std::vector<Tile>> grid;

    int columns, rows;
    int score, lives,nummberOfPellets,numberOfPowerPellets,catchPellets, catchPowerPellets,timeTaken,elapsedSeconds;

    int tile, offsetX, offsetY;

    Texture2D pacman_closed;
    Texture2D pacman_opened;

    Texture2D blinky;
    Texture2D pinky;
    Texture2D inky;
    Texture2D clyde;
    Texture2D frightenedTex;

    float angle;
    bool mouthOpen;
    float mouthTimer;

    bool powerActive;
    float powerTimer;

    Ghost blinkyG, pinkyG, inkyG, clydeG;

    float globalModeTimer = 0;
    bool isChasePhase = true;

    int doorRow, doorCol;

    int lastPacDir = 4;

    Game(Level level);

    void playing();

    std::vector<std::vector<int>> getMap();
    void recreateMap();
    void resetPositions();
    void calculateTile();

    void move(int _move);

    void initGhosts();
    void updateGhosts();
    void moveGhost(Ghost& g);

    int getNextDir(Ghost& g, int targetRow, int targetCol);

    void getTarget(Ghost& g, int& targetRow, int& targetCol,
                   int pacRow, int pacCol, int pacDir);

    void startTimer();
    void updateTimer();
};