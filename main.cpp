#include "raylib.h"
#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"
#include "Map.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#define MaxBullets 20

int main(){
    // kill 30 enemy to win the game
    const int winKill = 30;
    int score = 0;
    int EnemyKilled = 0;
    bool gameWin = false;
    InitWindow(740, 592, "2D Shooter");
    InitAudioDevice();
    SetTargetFPS(60);
    Sound shootSound = LoadSound("Assets/shoot.mp3");
    Music bgmusic = LoadMusicStream("Assets/backgroundMusic2.mp3");
    PlayMusicStream(bgmusic);
    std::srand(std::time(nullptr));
    Player player(150, 300);
    Map map;
    Bullet bullets[MaxBullets];

    std::vector<Enemy> enemies;

    // Create  enemies
    for(int i = 0; i < 5; i++){
        enemies.emplace_back(
            GetRandomValue(500, 700),
            GetRandomValue(74, 520)
        );
    }

    // Game Loop

    while(!WindowShouldClose()){
        // play background music 
         UpdateMusicStream(bgmusic);
         // Restare the game
         if(gameWin && IsKeyPressed(KEY_R)){
            gameWin = false;
            score = 0;
            EnemyKilled = 0;
            enemies.clear();
            //reset bullet
            for(int i = 0; i < MaxBullets; i++){
                bullets[i].Deactivate();
            }
            // agin create enemy
            for(int i = 0; i < 5; i++){
                enemies.emplace_back(
                GetRandomValue(500, 700),
                GetRandomValue(74, 520)
                );
            }
            // create new player agin
            player = Player(150, 300);

         }
       if(!gameWin){
        // Update Player

        player.Update();
        // Shoot Bullet

        if(IsKeyPressed(KEY_SPACE)){
            //play shoot sound
            PlaySound(shootSound);

            float angle = player.GetRotation() * DEG2RAD;

            float dx = cos(angle);
            float dy = sin(angle);

            for(int i = 0; i < MaxBullets; i++){
                if(!bullets[i].IsActive()){
                    // this is for correct player and bullet position;
                    float x = player.GetX();
                    float y = player.GetY();
                    if(player.GetRotation() == 270){
                        x+=21; 
                    }
                    if(player.GetRotation() == 0){
                        y += 21;
                    }
                    if(player.GetRotation() == 90){
                        x -= 21;
                    }
                    if(player.GetRotation() == 180){
                        y -= 21;
                    }
                    // shoot bullet;
                    bullets[i].Shoot(
                        x,
                        y,
                        dx,
                        dy
                    );

                    break;
                }
            }
        }

        // Update Bullets

        for(int i = 0; i <MaxBullets; i++){
            bullets[i].Update();
        }

        // Update Enemies

        for(auto &enemy : enemies){
            enemy.Update();
        }

        //  check collision between bullet and Enemies
        for(int i = 0; i < MaxBullets; i++){
            if(!bullets[i].IsActive())
                continue;

            Rectangle bulletRect ={
                bullets[i].GetX() - bullets[i].GetRadius(),
                bullets[i].GetY() - bullets[i].GetRadius(),
                bullets[i].GetRadius() * 2,
                bullets[i].GetRadius() * 2
            };

            for(int j = 0; j < enemies.size(); j++){
                if(!enemies[j].IsAlive())
                    continue;

                if(CheckCollisionRecs(bulletRect, enemies[j].GetRect())) {
                    bullets[i].Deactivate();

                    enemies[j].Kill();

                    score += 10;
                    EnemyKilled++;
                    // win condition
                    if(EnemyKilled >= winKill){
                        gameWin = true;
                    }
                    //Through new Enemy in the window
                    int newEnemy = GetRandomValue(2, 3);

                    for(int k = 0; k < newEnemy; k++){
                        if(enemies.size() >= 10) break;
                        enemies.emplace_back(
                            GetRandomValue(740, 900),
                            GetRandomValue(74, 520)
                        );
                    }

                    break;
                }
            }
        }

        // remove dead Enemies
        for(int i = enemies.size() - 1; i >= 0; i--){
            if(!enemies[i].IsAlive()){
                enemies.erase(enemies.begin() + i);
            }
        }

       }


        BeginDrawing();
        ClearBackground(RAYWHITE);
        // draw or set  Background in window
        map.Draw();
        // draw player
        player.Draw();
        //for draw bullet
        for(int i = 0; i < MaxBullets; i++)
        {
            bullets[i].Draw();
        }
        //for draw enemies
        for(auto &enemy : enemies)
        {
            enemy.Draw();
        }
        //FOR display score
        DrawText(
            TextFormat("Score : %d", score),
            10,
            10,
            30,
            RED
        );
        // for total Enemies killed
        DrawText(
            TextFormat("Enemies : %d", EnemyKilled),
            10,
            45,
            20,
            BLACK
        );
        // Draw win screen
        if(gameWin){
            DrawRectangle(
                0,
                0, 
                GetScreenWidth(),
                GetScreenHeight(),
                Fade(BLACK, 0.7f)
            );
            DrawText(
                "YOU WIN THE GAME",
                80,
                180,
                60,
                YELLOW
            );
            DrawText(
                TextFormat("Final Score : %d", score),
                220,
                260,
                30,
                WHITE
            );
            DrawText(
                "Press R to Restar the Game",
                170,
                320,
                30,
                GREEN
            );
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}