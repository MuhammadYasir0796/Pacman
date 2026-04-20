#include "raylib.h"
#include <vector>
#include "../includes/Game.h"
#include "../includes/GameOver.h"

enum class GameState{
    MENU,
    PLAYING,
    GAMEMENU,
    GAMEOVER
};

class Menu{
    public:
        void Start(){
            InitWindow(800,900,"PACMAN");
            SetTargetFPS(60);
            SetExitKey(KEY_NULL);

            Level currentLevel=Level::LEVEL1;
            GameState currentState=GameState::MENU;
            Game* game=nullptr;
            GameOver* gameover=nullptr;

            Texture2D title=LoadTexture("./assets/Title.png");
            Texture2D level1=LoadTexture("./assets/level_1.png");
            Texture2D level2=LoadTexture("./assets/level_2.png");
            Texture2D level3=LoadTexture("./assets/level_3.png");
            Texture2D hover_evel1=LoadTexture("./assets/hover_level_1.png");
            Texture2D hover_level2=LoadTexture("./assets/hover_level_2.png");
            Texture2D hover_level3=LoadTexture("./assets/hover_level_3.png");
            Texture2D exit_button=LoadTexture("./assets/Exit_Button.png");
            Texture2D hover_exit_button=LoadTexture("./assets/hover_Exit_Button.png");
            Texture2D right_button=LoadTexture("./assets/Menu_Button_Right.png");
            Texture2D left_button=LoadTexture("./assets/Menu_Button_Left.png");

            Vector2 level_1_pos = {
            (float)(GetScreenWidth()  / 2 - level1.width  / 2),
            (float)(GetScreenHeight() / 2 - level1.height / 2)
            }  ;

            Rectangle source_right_button={0.0f,0.0f,(float)right_button.width,(float)right_button.height};
            Rectangle source_left_button={0.0f,0.0f,(float)left_button.width,(float)left_button.height};
            Rectangle source_exit_button={0.0f,0.0f,(float)exit_button.width,(float)exit_button.height};
            
            Rectangle exit_button_rectangle={(GetScreenWidth()/2.0f-35.0f),(((GetScreenHeight()/2.0f) + (GetScreenHeight()/2.0f)/2.0f)-35.0f),70,70};
            Rectangle forward={0,0,0,0};
            Rectangle backward={0,0,0,0};
            if ((currentLevel==Level::LEVEL1 || currentLevel==Level::LEVEL2) && currentState==GameState::MENU )forward={(GetScreenWidth() + level_1_pos.x+level1.width)/2 ,( level_1_pos.y+level1.height/2 -20) ,50,50};
            if ((currentLevel==Level::LEVEL2 || currentLevel==Level::LEVEL3) && currentState==GameState::MENU ) backward={( level_1_pos.x)/2 ,( level_1_pos.y+level1.height/2 -20) ,50,50};

            float space=20;
            int font_size=20;
            float screenHeight=GetScreenHeight();
           // float screenWidth=GetScreenWidth();
            const char *text1="Developed BY:";
            const char *text2="Yasir,";
            const char *text3="View portfolio";
            const char *text4="Muaz,";
            const char *text5="View Linkedin";
            int width_text=MeasureText(text1,font_size);
            int width_text2=MeasureText(text2,font_size);
            int width_text4=MeasureText(text4,font_size);
            Rectangle bounds_text1={0.0f,(screenHeight-60.0f-(space*3.0f)),(float)width_text,(float)font_size};
            Rectangle bounds_text2={bounds_text1.width,(screenHeight-40.0f -(space*2.0f)),(float)width_text2,(float)font_size};
            Rectangle bounds_text3={(bounds_text2.width+bounds_text2.x) +10.0f,(screenHeight-40.0f -(space*2.0f)),(float)width_text,(float)font_size};
            Rectangle bounds_text4={bounds_text1.width,(screenHeight-20.0f -(space*1.0f)),(float)width_text4,(float)font_size};
            Rectangle bounds_text5={(bounds_text4.width+bounds_text4.x) +10.0f,(screenHeight-20.0f -(space*1.0f)),(float)width_text,(float)font_size};
            while (!WindowShouldClose())
            {
                if(currentState==GameState::MENU) SetWindowSize(800,900);
                Vector2 mouse=GetMousePosition();
                SetMouseCursor(MOUSE_CURSOR_ARROW);
                if(currentState==GameState::MENU){
                    Rectangle levels_rect={level_1_pos.x,level_1_pos.y,(float)level1.width,(float)level1.height};
            
                    bool is_mouse_hovering_levels=CheckCollisionPointRec(mouse,levels_rect);
                    bool is_mouse_hover_forward=CheckCollisionPointRec(mouse,forward);
                    bool is_mouse_hover_backward=CheckCollisionPointRec(mouse,backward);
                    bool is_mouse_hover_exit_button=CheckCollisionPointRec(mouse,exit_button_rectangle);
                    bool is_mouse_hover_text3=CheckCollisionPointRec(mouse,bounds_text3);
                    bool is_mouse_hover_text5=CheckCollisionPointRec(mouse,bounds_text5);
            
                    if(is_mouse_hovering_levels || is_mouse_hover_forward ||is_mouse_hover_backward || is_mouse_hover_exit_button || is_mouse_hover_text3 || is_mouse_hover_text5) SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
                    else  SetMouseCursor(MOUSE_CURSOR_ARROW);

                    if(is_mouse_hovering_levels && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        SetWindowSize(1280, 720);
                        game=new Game(currentLevel);
                        game->startTimer();   
                        currentState=GameState::PLAYING;
                    }

                    if( is_mouse_hover_forward && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ){
                        if(currentLevel==Level::LEVEL1) currentLevel=Level::LEVEL2;
                        else currentLevel=Level::LEVEL3;
                        if (currentLevel==Level::LEVEL1 || currentLevel==Level::LEVEL2 )forward={(GetScreenWidth() + level_1_pos.x+level1.width)/2 ,( level_1_pos.y+level1.height/2 -20) ,50,50};
                        else forward={0,0,0,0};
                        if (currentLevel==Level::LEVEL2 || currentLevel==Level::LEVEL3 ) backward={( level_1_pos.x)/2 ,( level_1_pos.y+level1.height/2 -20) ,50,50};
                        else backward={0,0,0,0};
                    }else if( is_mouse_hover_backward && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ){
                        if(currentLevel==Level::LEVEL3) currentLevel=Level::LEVEL2;
                        else currentLevel=Level::LEVEL1;
                        if (currentLevel==Level::LEVEL1 || currentLevel==Level::LEVEL2 )forward={(GetScreenWidth() + level_1_pos.x+level1.width)/2 ,( level_1_pos.y+level1.height/2 -20) ,50,50};
                        else forward={0,0,0,0};
                        if (currentLevel==Level::LEVEL2 || currentLevel==Level::LEVEL3 ) backward={( level_1_pos.x)/2 ,( level_1_pos.y+level1.height/2 -20) ,50,50};
                        else backward={0,0,0,0};
                    }else if(is_mouse_hover_exit_button && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        break;
                    }
                    if(is_mouse_hover_text3 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) OpenURL("https://yasiraminbrohi.github.io/portfolio/");
                    if(is_mouse_hover_text5 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) OpenURL("https://www.linkedin.com/in/muaz-ahmad-khan-b39566404/");
                    BeginDrawing();
            
                    ClearBackground(BLACK);

               // DrawTexture(background,0,0,WHITE);
                    DrawTexture(title,(GetScreenWidth()/2 - title.width/2),150,WHITE);
                    if(currentLevel==Level::LEVEL1){
                        if(is_mouse_hovering_levels) DrawTexture(hover_evel1,level_1_pos.x,level_1_pos.y,WHITE);
                        else DrawTexture(level1,level_1_pos.x,level_1_pos.y,WHITE);
                        DrawTexturePro(right_button,source_right_button,forward,(Vector2){0,0},0.0f,WHITE);
                    }else if(currentLevel==Level::LEVEL2){
                        if(is_mouse_hovering_levels) DrawTexture(hover_level2,level_1_pos.x,level_1_pos.y,WHITE);
                        else DrawTexture(level2,level_1_pos.x,level_1_pos.y,WHITE);
                        DrawTexturePro(right_button,source_right_button,forward,(Vector2){0,0},0.0f,WHITE);
                       DrawTexturePro(left_button,source_left_button,backward,(Vector2){0,0},0.0f,WHITE);
                    }else if(currentLevel==Level::LEVEL3){
                        if(is_mouse_hovering_levels) DrawTexture(hover_level3,level_1_pos.x,level_1_pos.y,WHITE);
                        else DrawTexture(level3,level_1_pos.x,level_1_pos.y,WHITE);
                        DrawTexturePro(left_button,source_left_button,backward,(Vector2){0,0},0.0f,WHITE);
                    }
                    if(is_mouse_hover_exit_button) DrawTexturePro(hover_exit_button,source_exit_button,exit_button_rectangle,(Vector2){0,0},0.0f,WHITE);
                    else DrawTexturePro(exit_button,source_exit_button,exit_button_rectangle,(Vector2){0,0},0.0f,WHITE);

                    DrawText(text1,bounds_text1.x,bounds_text1.y,font_size,WHITE);
                    DrawText(text2,bounds_text2.x,bounds_text2.y,font_size,WHITE);
                    if(is_mouse_hover_text3) DrawText(text3,bounds_text3.x,bounds_text3.y,font_size+5,RED);
                    else DrawText(text3,bounds_text3.x,bounds_text3.y,font_size,WHITE);
                    DrawText(text4,bounds_text4.x,bounds_text4.y,font_size,WHITE);
                    if(is_mouse_hover_text5) DrawText(text5,bounds_text5.x,bounds_text5.y,font_size+5,RED);
                    else DrawText(text5,bounds_text5.x,bounds_text5.y,font_size,WHITE);
                EndDrawing();
                }
                else if(currentState==GameState::PLAYING){
                    game->updateTimer();   
                    game->playing();
                    
                    if( IsKeyPressed(KEY_ESCAPE) || game->gameOver){
                        bool won=false;
                        if(game->numberOfPowerPellets==game->catchPowerPellets && game->nummberOfPellets==game->catchPellets) won=true;
                        gameover = new GameOver(won,game->numberOfPowerPellets, game->nummberOfPellets, game->catchPowerPellets,game->catchPellets,game->elapsedSeconds,game->score);
                        delete game;
                        game=nullptr;
                        currentState=GameState::GAMEOVER;
                    }
                }
                else if(currentState==GameState::GAMEOVER){
                    
                    gameover->gameOver();

                    if(gameover->clickMainMenu){
                        delete gameover;
                        gameover=nullptr;
                        currentState=GameState::MENU;
                    }
                    else if(gameover->clickPlayAgain){
                        delete gameover;
                        gameover=nullptr;
                        currentState=GameState::PLAYING;
                        game=new Game(currentLevel);
                         game->startTimer();
                    }
                   
                }
                
            }
            CloseWindow();
        }
};

int main(){
    Menu menu;
    menu.Start();
    return 0;
}