    #include "../includes/Game.h"

// ─────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────
Game::Game(Level l){
    currentLevel = l;
    score = 0;
    numberOfPowerPellets=0;
    nummberOfPellets=0;
    catchPellets=0;
    catchPowerPellets=0;
    lives = 3;
    gameOver=false;
    angle = 0.0f;
    mouthOpen = false;
    mouthTimer = 0.0f;
    timeTaken=GetTime();

    recreateMap();
    calculateTile();

    pacman_closed  = LoadTexture("./assets/pacman_Mouth_Closed.png");
    pacman_opened  = LoadTexture("./assets/pacman_Mouth_Opened.png");
    blinky         = LoadTexture("./assets/blinky.png");
    pinky          = LoadTexture("./assets/pinky.png");
    inky           = LoadTexture("./assets/inky.png");
    clyde          = LoadTexture("./assets/clyde.png");
    frightenedTex  = LoadTexture("./assets/white_ghost.png");

    initGhosts();

    powerActive = false;
    powerTimer  = 0;
}
    void Game::playing(){
       if(lives<=0){
        gameOver=true;
        return ;
       }
       if(catchPellets == nummberOfPellets && catchPowerPellets==numberOfPowerPellets) {
            gameOver=true;
            return;
        }
        std::cout<<"Pellets : "<<nummberOfPellets<<", total pellets: "<<catchPellets<<std::endl;
        std::cout<<"Power Pellets : "<<numberOfPowerPellets<<", catchen power pellets: "<<catchPowerPellets<<std::endl<<std::endl;
        static float moveTimer=0;
        float delay=0.13f;  // Pac-Man speed (slightly faster than ghosts)
         moveTimer+=GetFrameTime();
        if(moveTimer>=delay){
            if(IsKeyDown(KEY_W) ||IsKeyDown(KEY_UP)) move(1);
            else if(IsKeyDown(KEY_A) ||IsKeyDown(KEY_LEFT) ) move(2);
            else if(IsKeyDown(KEY_S) ||IsKeyDown(KEY_DOWN) ) move(3);
            else if(IsKeyDown(KEY_D) ||IsKeyDown(KEY_RIGHT) ) move(4);
            moveTimer=0;
        }
        
        const std::string score_text="Score";
        const std::string lives_text="Lives";
        std::string level_text;
        if(currentLevel==Level::LEVEL1) level_text="Level 1";
        else if(currentLevel==Level::LEVEL2) level_text="Level 2";
        else if(currentLevel==Level::LEVEL3) level_text="Level 3";

        Rectangle pacman_source={
            0,
            0,
            (float)pacman_closed.width,
            (float)pacman_closed.height
        };
        Vector2 origin={tile/2.0f,tile/2.0f};

        mouthTimer-=GetFrameTime();
        if(mouthTimer<=0.0f) mouthOpen=false;

        updateGhosts(); 
        BeginDrawing();
            ClearBackground(BLACK);

            for(int i=0;i<rows;i++){
                for(int j=0;j<columns;j++){
                    int x=offsetX+ j*tile;
                    int y=offsetY+ i*tile;

                    Rectangle pacman_dest={
                        (float)x+tile/2,
                        (float)y +tile/2,
                        (float)tile,
                        (float)tile
                    };
                    if (grid[i][j] == Tile::WALL) {
                        DrawRectangle(x, y, tile, tile, DARKBLUE);
                        DrawRectangleLines(x, y, tile, tile, BLUE);
                    }
                    else if(grid[i][j]==Tile::PELLET) DrawCircle(x+tile/2,y+tile/2,tile/8,WHITE);
                    else if(grid[i][j]==Tile::POWER_PELLET) DrawCircle(x+tile/2,y+tile/2,8,WHITE);
                    else if (grid[i][j] == Tile::GHOST_DOOR) {
                    DrawRectangle(x, y, tile, tile, MAGENTA);
                    }                      
                    else if(grid[i][j]==Tile::PACMAN){
                        Texture2D pac=mouthOpen ? pacman_opened : pacman_closed;
                        DrawTexturePro(pac,pacman_source,pacman_dest,origin,angle,WHITE);
                    }
                    else if(grid[i][j]==Tile::BLINKY){
                        Texture2D tex = (blinkyG.mode == GhostMode::FRIGHTENED) ? frightenedTex : blinky;
                        DrawTextureEx(tex, {(float)x,(float)y}, 0.0f, (float)tile/tex.width, WHITE);
                    }
                    else if(grid[i][j]==Tile::PINKY){
                        Texture2D tex = (pinkyG.mode == GhostMode::FRIGHTENED) ? frightenedTex : pinky;
                        DrawTextureEx(tex, {(float)x,(float)y}, 0.0f, (float)tile/tex.width, WHITE);
                    }
                    else if(grid[i][j]==Tile::INKY) {
                        Texture2D tex = (inkyG.mode == GhostMode::FRIGHTENED) ? frightenedTex : inky;
                        DrawTextureEx(tex, {(float)x,(float)y}, 0.0f, (float)tile/tex.width, WHITE);
                    }
                    else if(grid[i][j]==Tile::CLYDE){
                        Texture2D tex = (clydeG.mode == GhostMode::FRIGHTENED) ? frightenedTex : clyde;
                        DrawTextureEx(tex, {(float)x,(float)y}, 0.0f, (float)tile/tex.width, WHITE);
                    }
                }
            }
            DrawText(score_text.c_str(),tile,rows+tile+offsetY,35,WHITE);
            DrawText(std::to_string(score).c_str(),(offsetX/2),rows+(tile)+offsetY+45,35,WHITE);
            DrawText(lives_text.c_str(),(columns+1)*tile+offsetX,rows+tile+offsetY,35,WHITE);
            DrawText(level_text.c_str(),((tile*(columns-5)) + 2*offsetX)/2,(offsetY+tile*rows + 720-50)/2,50,WHITE );
            DrawText(std::to_string(lives).c_str(),(columns+2)*tile+offsetX,rows+tile+offsetY + 45,35,WHITE );
        EndDrawing();
    }
    std::vector<std::vector<int>> Game::getMap(){
        std::vector<std::vector<int>> map;              //0=empty, 1=wall, 2=pellet, 3=power pellet
        if(currentLevel==Level::LEVEL1){
            map = {
            //   0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1},
                {1, 3, 1, 0, 1, 2, 1, 0, 0, 0, 1, 2, 1, 0, 2, 1, 1, 2, 0, 1, 2, 1, 0, 0, 0, 1, 2, 1, 0, 1, 3, 1},
                {1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 4, 4, 4, 4, 1, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1},
                {1, 2, 2, 2, 1, 2, 1, 1, 2, 2, 2, 2, 1, 1, 6, 0, 0, 7, 1, 1, 2, 2, 2, 2, 2, 1, 2, 1, 2, 2, 2, 1},
                {1, 1, 1, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1, 1},  // ← door row
                {0, 0, 0, 2, 1, 2, 2, 2, 2, 2, 1, 1, 1, 1, 8, 0, 0, 9, 1, 1, 1, 1, 2, 2, 2, 2, 2, 1, 2, 0, 0, 0},  // ← ghost house
                {1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1},  // ← ghost house
                {0, 0, 0, 2, 1, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 1, 2, 0, 0, 0},  // ← ghost house
                {1, 1, 1, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1, 1},
                {1, 2, 2, 2, 1, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 5, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 1, 2, 2, 2, 1},
                {1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1},
                {1, 3, 1, 0, 1, 2, 1, 0, 0, 0, 1, 2, 1, 0, 2, 1, 1, 2, 0, 1, 2, 1, 0, 0, 0, 1, 2, 1, 0, 1, 3, 1},
                {1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
            };
        }else if(currentLevel==Level::LEVEL2){
            map = {
            //   0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                {1, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 1},
                {1, 2, 1, 1, 2, 2, 1, 2, 1, 1, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 1, 1, 2, 1, 2, 2, 1, 1, 2, 1},
                {1, 3, 1, 1, 2, 2, 1, 2, 1, 0, 0, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 0, 0, 1, 2, 1, 2, 2, 1, 1, 3, 1},
                {1, 2, 1, 1, 2, 2, 1, 2, 1, 1, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 1, 1, 2, 1, 2, 2, 1, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 4, 4, 4, 4, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1},
                {1, 2, 1, 1, 2, 1, 1, 1, 2, 2, 2, 2, 1, 1, 6, 0, 0, 7, 1, 1, 2, 2, 2, 2, 1, 1, 1, 2, 1, 1, 2, 1},
                {1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 2, 1, 1, 0, 0, 0, 0, 1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1},
                {0, 0, 0, 2, 2, 1, 2, 2, 2, 2, 1, 2, 1, 1, 8, 0, 0, 9, 1, 1, 2, 1, 2, 2, 2, 2, 1, 2, 2, 0, 0, 0},
                {1, 1, 1, 2, 2, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 2, 2, 1, 1, 1},
                {0, 0, 0, 2, 2, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 2, 2, 0, 0, 0},
                {1, 1, 1, 2, 2, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 2, 2, 1, 1, 1},
                {1, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 5, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2, 2, 1},
                {1, 2, 1, 1, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 2, 1, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1},
                {1, 3, 1, 1, 2, 1, 1, 1, 2, 1, 0, 2, 1, 0, 2, 1, 1, 2, 0, 1, 2, 0, 1, 2, 1, 1, 1, 2, 1, 1, 3, 1},
                {1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
            };
        }else if(currentLevel==Level::LEVEL3){
            map = {
            //   0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                {1, 2, 2, 2, 1, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 1, 2, 2, 2, 1},
                {1, 2, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 2, 1},
                {1, 3, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 0, 1, 2, 1, 1, 2, 1, 0, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 3, 1},
                {1, 2, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 4, 4, 4, 4, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1},
                {1, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 1, 1, 6, 0, 0, 7, 1, 1, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 1},
                {1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1},
                {0, 0, 0, 2, 1, 2, 1, 2, 2, 2, 1, 2, 1, 1, 8, 0, 0, 9, 1, 1, 2, 1, 2, 2, 2, 1, 2, 1, 2, 0, 0, 0},
                {1, 1, 1, 2, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 2, 1, 1, 1},
                {0, 0, 0, 2, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 2, 0, 0, 0},
                {1, 1, 1, 2, 1, 2, 1, 2, 2, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 2, 2, 2, 1, 2, 1, 2, 1, 1, 1},
                {1, 2, 2, 2, 1, 2, 1, 1, 1, 2, 2, 2, 2, 2, 2, 5, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 2, 1, 2, 2, 2, 1},
                {1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1},
                {1, 3, 1, 2, 1, 1, 1, 2, 1, 0, 2, 1, 0, 2, 1, 1, 1, 1, 2, 0, 1, 2, 0, 1, 2, 1, 1, 1, 2, 1, 3, 1},
                {1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1},
                {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
                {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
            };
        }
        return map;
    }
    void Game::recreateMap(){
        std::vector<std::vector<int>> map=getMap();
        
        rows=map.size();
        columns=map[0].size();
        grid.resize(rows,std::vector<Tile>(columns));
        for(int i=0;i<rows;i++){
            for(int j=0;j<columns;j++){
                if(map[i][j]==1) grid[i][j]=Tile::WALL;
                else if(map[i][j]==2) {grid[i][j]=Tile::PELLET; nummberOfPellets++;}
                else if(map[i][j]==3) {grid[i][j]=Tile::POWER_PELLET;numberOfPowerPellets++;}
                else if(map[i][j]==4) grid[i][j]=Tile::GHOST_DOOR;
                else if(map[i][j]==5) grid[i][j]=Tile::PACMAN;
                else if(map[i][j]==6) grid[i][j]=Tile::BLINKY;
                else if(map[i][j]==7) grid[i][j]=Tile::PINKY;
                else if(map[i][j]==8) grid[i][j]=Tile::INKY;
                else if(map[i][j]==9) grid[i][j]=Tile::CLYDE;
                else grid[i][j]=Tile::EMPTY;
            }
        }
    }

    void Game::resetPositions() {
        // Restore tiles under ghosts first
        Ghost* ghosts[] = {&blinkyG, &pinkyG, &inkyG, &clydeG};
        for (Ghost* g : ghosts) {
            if (grid[g->row][g->col] == g->type) {
                grid[g->row][g->col] = g->underTile;
            }
        }

        // Clear current Pacman
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                if (grid[i][j] == Tile::PACMAN) {
                    grid[i][j] = Tile::EMPTY;
                }
            }
        }

        // Place everyone at spawn points according to the original map
        std::vector<std::vector<int>> map = getMap();
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                int val = map[i][j];
                if      (val == 5) grid[i][j] = Tile::PACMAN;
                else if (val == 6) grid[i][j] = Tile::BLINKY;
                else if (val == 7) grid[i][j] = Tile::PINKY;
                else if (val == 8) grid[i][j] = Tile::INKY;
                else if (val == 9) grid[i][j] = Tile::CLYDE;
            }
        }

        // Reset game state
        initGhosts();
        lastPacDir = 4;
        angle      = 0;
        powerActive = false;
        powerTimer  = 0;
    }

    void Game::calculateTile() {
        int tileW = 1280 / columns;
        int tileH = 640  / rows;
        tile    = std::min(tileW, tileH);
        offsetX = (1280 - columns * tile) / 2;
        offsetY = (640  - rows    * tile) / 2;
    }
    void Game::move(int _move){
        int pacmanX=-1,pacmanY=-1,newX,newY;
        float tempAngle;
        bool willEat=false  ;
        
        for(int i=0;i<rows;i++){
            for(int j=0;j<columns;j++){
                if(grid[i][j]==Tile::PACMAN){
                    pacmanX=j;
                    pacmanY=i;
                }
            }
        }
        if(pacmanX==-1) return ;
        if(_move==1){
            newX=pacmanX;
            newY=pacmanY-1;
            tempAngle=270.0f;
        }else if(_move==2){
            newX=pacmanX-1;
            newY=pacmanY;
            tempAngle=180.0f;
        }else if(_move==3){
            newX=pacmanX;
            newY=pacmanY+1;
            tempAngle=90.0f;
        }else if(_move==4){
            newX=pacmanX+1;
            newY=pacmanY;
            tempAngle=0.0f;
        }
       // if(newX<0 || newX>=columns || newY<0 || newY>=rows) return;
        if(newX<0) newX=columns-1;
        else if(newX>=columns) newX=0;
        else if(newY<0) newY=rows-1;
        else if(newY>=rows) newY=0;

        Tile target = grid[newY][newX];

        // ✅ ghost collision — pacman walks into ghost
        if (target == Tile::BLINKY || target == Tile::PINKY ||
            target == Tile::INKY   || target == Tile::CLYDE) {
            if (powerActive) {
                score += 200;
                Ghost* ghosts[] = {&blinkyG, &pinkyG, &inkyG, &clydeG};
                for (Ghost* gh : ghosts) {
                    if (gh->row == newY && gh->col == newX) {
                        gh->row = gh->spawnRow;  // ✅ dynamic
                        gh->col= gh->spawnCol;
                        gh->inHouse = true;
                        gh->exitTimer = 3.0f;
                        gh->mode = GhostMode::CHASE;
                        grid[newY][newX] = Tile::EMPTY;

                    }
                }
            } else {
                lives--;
                resetPositions();
            }
            return;
        }

        if(grid[newY][newX]==Tile::EMPTY || grid[newY][newX]==Tile::PELLET || grid[newY][newX]==Tile::POWER_PELLET){
            if(grid[newY][newX]==Tile::PELLET) {
                score++;
                catchPellets++;
                willEat=true;
            }else if(grid[newY][newX]==Tile::POWER_PELLET){
                score       += 5;
                catchPowerPellets++;
                powerActive  = true;
                powerTimer   = 8.0f;
                blinkyG.mode = GhostMode::FRIGHTENED;
                pinkyG.mode  = GhostMode::FRIGHTENED;
                inkyG.mode   = GhostMode::FRIGHTENED;
                clydeG.mode  = GhostMode::FRIGHTENED;
            }
            grid[pacmanY][pacmanX]=Tile::EMPTY;
            grid[newY][newX]=Tile::PACMAN;
            angle=tempAngle;
        }
        if(willEat){
            mouthOpen=true;
            mouthTimer=0.2f;
        }
        lastPacDir = _move;
    }
// ── helper: Euclidean distance squared (matches classic Pac-Man) ──
static int dist(int r1, int c1, int r2, int c2) {
    return (r1 - r2) * (r1 - r2) + (c1 - c2) * (c1 - c2);
}


// ── init ghosts after recreateMap() ─────────────────────────
void Game::initGhosts() {
    doorRow = -1;
    doorCol = -1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (grid[i][j] == Tile::GHOST_DOOR) {
                doorRow = i;
                doorCol = j;
                break;
            }
        }
        if (doorRow != -1) break;
    }

    // Scatter targets: walkable tiles NEAR corners (not the wall corners themselves)
    // Top-right area, Top-left area, Bottom-right area, Bottom-left area
    // These are open corridor tiles the ghosts can actually reach
    int scatterBlinkyR = 1, scatterBlinkyC = columns - 2;  // top-right corridor
    int scatterPinkyR  = 1, scatterPinkyC  = 1;             // top-left corridor
    int scatterInkyR   = rows - 2, scatterInkyC = columns - 2; // bottom-right corridor
    int scatterClydeR  = rows - 2, scatterClydeC = 1;       // bottom-left corridor

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {

            if (grid[i][j] == Tile::BLINKY) {
                blinkyG.row = i; blinkyG.col = j;
                blinkyG.homeRow = scatterBlinkyR; blinkyG.homeCol = scatterBlinkyC;
                blinkyG.spawnRow = i; blinkyG.spawnCol = j;
                blinkyG.prevRow = -1; blinkyG.prevCol = -1;  // No previous → won't block first move
                blinkyG.type = Tile::BLINKY; blinkyG.underTile = Tile::EMPTY;
                blinkyG.mode = GhostMode::CHASE;
                blinkyG.moveTimer = 0; blinkyG.moveDelay = 0.14f;  // Fast — always on your tail
                blinkyG.inHouse = true; blinkyG.exiting = false; blinkyG.exitTimer = 0.0f;
            }
            if (grid[i][j] == Tile::PINKY) {
                pinkyG.row = i; pinkyG.col = j;
                pinkyG.homeRow = scatterPinkyR; pinkyG.homeCol = scatterPinkyC;
                pinkyG.spawnRow = i; pinkyG.spawnCol = j;
                pinkyG.prevRow = -1; pinkyG.prevCol = -1;
                pinkyG.type = Tile::PINKY; pinkyG.underTile = Tile::EMPTY;
                pinkyG.mode = GhostMode::CHASE;
                pinkyG.moveTimer = 0; pinkyG.moveDelay = 0.16f;  // Slightly slower
                pinkyG.inHouse = true; pinkyG.exiting = false; pinkyG.exitTimer = 2.0f;
            }
            if (grid[i][j] == Tile::INKY) {
                inkyG.row = i; inkyG.col = j;
                inkyG.homeRow = scatterInkyR; inkyG.homeCol = scatterInkyC;
                inkyG.spawnRow = i; inkyG.spawnCol = j;
                inkyG.prevRow = -1; inkyG.prevCol = -1;
                inkyG.type = Tile::INKY; inkyG.underTile = Tile::EMPTY;
                inkyG.mode = GhostMode::CHASE;
                inkyG.moveTimer = 0; inkyG.moveDelay = 0.18f;
                inkyG.inHouse = true; inkyG.exiting = false; inkyG.exitTimer = 4.0f;
            }
            if (grid[i][j] == Tile::CLYDE) {
                clydeG.row = i; clydeG.col = j;
                clydeG.homeRow = scatterClydeR; clydeG.homeCol = scatterClydeC;
                clydeG.spawnRow = i; clydeG.spawnCol = j;
                clydeG.prevRow = -1; clydeG.prevCol = -1;
                clydeG.type = Tile::CLYDE; clydeG.underTile = Tile::EMPTY;
                clydeG.mode = GhostMode::CHASE;
                clydeG.moveTimer = 0; clydeG.moveDelay = 0.20f;
                clydeG.inHouse = true; clydeG.exiting = false; clydeG.exitTimer = 6.0f;
            }
        }
    }

    // Reset mode timer so scatter/chase cycle starts fresh
    modeTimer = 0.0f;
    isChasePhase = false; // Start in scatter for 7s, then chase
}
// ── get target tile for each ghost ──────────────────────────
void Game::getTarget(Ghost& g, int& targetRow, int& targetCol,
                    int pacRow, int pacCol, int pacDir)
{
    if (g.mode == GhostMode::SCATTER) {
        targetRow = g.homeRow;
        targetCol = g.homeCol;
        return;
    }

    if (g.mode == GhostMode::FRIGHTENED) {
        targetRow = rand() % rows;
        targetCol = rand() % columns;
        return;
    }

    if (g.type == Tile::BLINKY) {
        targetRow = pacRow;
        targetCol = pacCol;
    }
    else if (g.type == Tile::PINKY) {
        targetRow = pacRow;
        targetCol = pacCol;
        if      (pacDir == 1) targetRow -= 4;
        else if (pacDir == 2) targetCol -= 4;
        else if (pacDir == 3) targetRow += 4;
        else if (pacDir == 4) targetCol += 4;
    }
    else if (g.type == Tile::INKY) {
        int pivotRow = pacRow;
        int pivotCol = pacCol;

        if      (pacDir == 1) pivotRow -= 2;
        else if (pacDir == 3) pivotRow += 2;
        else if (pacDir == 2) pivotCol -= 2;
        else if (pacDir == 4) pivotCol += 2;

        targetRow = pivotRow + (pivotRow - blinkyG.row);
        targetCol = pivotCol + (pivotCol - blinkyG.col);
    }
    else if (g.type == Tile::CLYDE) {
        // Clyde chases when far (>8 tiles), scatters when close
        // Using squared distance: 8 tiles = 64 squared
        if (dist(g.row, g.col, pacRow, pacCol) > 64) {
            targetRow = pacRow;
            targetCol = pacCol;
        } else {
            targetRow = g.homeRow;
            targetCol = g.homeCol;
        }
    }

    targetRow = std::max(0, std::min(rows-1, targetRow));
    targetCol = std::max(0, std::min(columns-1, targetCol));
}
// ── choose best next direction toward target ─────────────────
int Game::getNextDir(Ghost& g, int tr, int tc) {
    // Direction priority: Up(1), Left(2), Down(3), Right(4)
    // This matches the classic Pac-Man tie-breaking order
    int dRow[] = {-1, 0, 1, 0};
    int dCol[] = { 0,-1, 0, 1};
    int dirs[] = { 1, 2, 3, 4};

    int best = -1, bestDist = INT_MAX;
    int reverseDir = -1;  // Track the reverse direction as last resort

    std::vector<int> validDirs;  // For frightened mode random choice

    for (int i = 0; i < 4; i++) {
        int nr = g.row + dRow[i];
        int nc = g.col + dCol[i];

        // 1. Handle wrap-around (tunnel)
        if (nc < 0) nc = columns - 1;
        else if (nc >= columns) nc = 0;

        // 2. Bounds check rows
        if (nr < 0 || nr >= rows) continue;

        Tile t = grid[nr][nc];
        if (t == Tile::WALL) continue;
        if (t == Tile::GHOST_DOOR && !g.exiting) continue;

        // 3. Check if this is going backward (reversal)
        if (nr == g.prevRow && nc == g.prevCol) {
            reverseDir = dirs[i]; // Remember it as last resort
            continue;
        }

        validDirs.push_back(dirs[i]);

        int d = dist(nr, nc, tr, tc);
        if (d < bestDist) {
            bestDist = d;
            best = dirs[i];
        }
    }

    // Frightened mode: pick a random valid direction
    if (g.mode == GhostMode::FRIGHTENED && !validDirs.empty()) {
        return validDirs[rand() % validDirs.size()];
    }

    // If no forward direction found, allow reversal as fallback
    // This prevents ghosts from getting permanently stuck
    if (best == -1 && reverseDir != -1) {
        return reverseDir;
    }

    return best;
}
// ── move a single ghost one tile (logic only) ────────────────
void Game::moveGhost(Ghost& g) {

    int pacRow=-1,pacCol=-1;

    for(int i=0;i<rows;i++)
        for(int j=0;j<columns;j++)
            if(grid[i][j]==Tile::PACMAN){
                pacRow=i; pacCol=j;
            }

    if(pacRow==-1) return;

    int tr,tc;
    getTarget(g,tr,tc,pacRow,pacCol,lastPacDir);

    int dir=getNextDir(g,tr,tc);
    if(dir==-1) return;

    int dRow[] = {0, -1, 0, 1, 0};
    int dCol[] = {0,  0,-1, 0, 1};

    int nr=g.row+dRow[dir];
    int nc=g.col+dCol[dir];

    if(nc<0) nc=columns-1;
    if(nc>=columns) nc=0;

    // collision with pacman
    if(grid[nr][nc]==Tile::PACMAN){
        if(g.mode==GhostMode::FRIGHTENED){
            score+=200;
            g.row=g.spawnRow;
            g.col=g.spawnCol;
            g.inHouse=true;
            g.exitTimer=3.0f;
            g.mode=GhostMode::CHASE;
            g.underTile = Tile::EMPTY; 
            return;
        }else{
            lives--;
            resetPositions();
            return;
        }
    }

    g.prevRow=g.row;
    g.prevCol=g.col;

    g.row=nr;
    g.col=nc;
}
// ── helper: force ghosts to reverse direction on mode switch ─
// Swaps current and previous so the ghost's "no reversal" rule
// will force it to go the opposite way on its next move
static void reverseGhost(Ghost& g) {
    g.prevRow = g.row;
    g.prevCol = g.col;
    // Don't actually move — the next getNextDir call will see
    // prevRow/prevCol = current pos, so the only valid "forward"
    // directions will be the reversed ones
}

// ── update all ghosts every frame ────────────────────────────
void Game::updateGhosts() {
    float dt = GetFrameTime();
    int oldLives = lives;

    Ghost* ghosts[] = {&blinkyG, &pinkyG, &inkyG, &clydeG};

    // ── Step 0: Mode cycling (Scatter ↔ Chase) ──────────────
    // Runs BEFORE movement so ghosts react to the new mode immediately.
    // Classic Pac-Man cycle: 7s Scatter → 20s Chase → 7s Scatter → 20s Chase …
    if (!powerActive) {
        GhostMode prevMode = isChasePhase ? GhostMode::CHASE : GhostMode::SCATTER;

        modeTimer += dt;  // ← THIS WAS MISSING — ghosts were stuck in SCATTER forever

        if (!isChasePhase && modeTimer >= 7.0f) {
            // Scatter phase ended → switch to Chase
            isChasePhase = true;
            modeTimer = 0.0f;
        } else if (isChasePhase && modeTimer >= 20.0f) {
            // Chase phase ended → switch to Scatter
            isChasePhase = false;
            modeTimer = 0.0f;
        }

        GhostMode newMode = isChasePhase ? GhostMode::CHASE : GhostMode::SCATTER;

        // Apply mode to all non-frightened ghosts; reverse on transitions
        if (prevMode != newMode) {
            for (Ghost* g : ghosts) {
                if (g->mode != GhostMode::FRIGHTENED) {
                    g->mode = newMode;
                    reverseGhost(*g);  // ghosts reverse direction on mode change
                }
            }
        } else {
            // Keep non-frightened ghosts in the current phase mode
            for (Ghost* g : ghosts) {
                if (g->mode != GhostMode::FRIGHTENED) {
                    g->mode = newMode;
                }
            }
        }
    }

    // ── Frightened timer ─────────────────────────────────────
    if (powerActive) {
        powerTimer -= dt;
        if (powerTimer <= 0) {
            powerActive = false;
            GhostMode currentPhase = isChasePhase ? GhostMode::CHASE : GhostMode::SCATTER;
            for (Ghost* g : ghosts) {
                if (g->mode == GhostMode::FRIGHTENED) {
                    g->mode = currentPhase;
                    reverseGhost(*g);
                }
            }
        }
    }

    // ── Step 1: Remove all ghosts from grid safely ──────────
    for (Ghost* g : ghosts) {
        if (grid[g->row][g->col] == g->type) {
            grid[g->row][g->col] = g->underTile;
            // ✅ never leave another ghost tile behind
            Tile t = grid[g->row][g->col];
            if (t == Tile::BLINKY || t == Tile::PINKY ||
                t == Tile::INKY   || t == Tile::CLYDE)
                grid[g->row][g->col] = Tile::EMPTY;
        }
    }

    // ── Step 2: Move logic ──────────────────────────────────
    for (Ghost* g : ghosts) {
        if (g->inHouse) {
            g->exitTimer -= dt;
            if (g->exitTimer <= 0) {
                g->inHouse  = false;
                g->exiting  = true;
            } else continue;
        }

        // Frightened ghosts move slower (more vulnerable)
        float currentDelay = (g->mode == GhostMode::FRIGHTENED)
                             ? 0.25f : g->moveDelay;

        g->moveTimer += dt;
        if (g->moveTimer < currentDelay) continue;
        g->moveTimer = 0;

        if (g->exiting) {
            if (doorRow == -1) { g->exiting = false; continue; }

            int nr = g->row;
            int nc = g->col;

            if      (g->col != doorCol)    nc += (g->col < doorCol) ? 1 : -1;
            else if (g->row > doorRow)     nr -= 1;
            else {
                g->exiting = false;
                if (g->row - 1 >= 0) g->row -= 1;
                continue;
            }

            // ✅ store what's under before moving
            Tile under = grid[nr][nc];
            if (under != Tile::BLINKY && under != Tile::PINKY &&
                under != Tile::INKY   && under != Tile::CLYDE)
                g->underTile = under;
            else
                g->underTile = Tile::EMPTY;

            g->prevRow = g->row;
            g->prevCol = g->col;
            g->row = nr;
            g->col = nc;
        } else {
            moveGhost(*g);
            if (lives < oldLives) return;
        }
    }

    // ── Step 3: Place ghosts back on grid ────────────────────
    for (Ghost* g : ghosts) {
        Tile current = grid[g->row][g->col];

        // ✅ never chain ghost types as underTile
        if (current == Tile::BLINKY || current == Tile::PINKY ||
            current == Tile::INKY   || current == Tile::CLYDE)
            g->underTile = Tile::EMPTY;
        else
            g->underTile = current;

        grid[g->row][g->col] = g->type;
    }
}

void Game::startTimer(){
    timeTaken=GetTime();
}
void Game::updateTimer(){
    if(!gameOver){
        elapsedSeconds = (int)(GetTime() - timeTaken);
    }
}