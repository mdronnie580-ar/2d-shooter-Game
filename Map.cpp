#include "Map.h"
#include "raylib.h"
Map::Map(){
    ground = LoadTexture("Assets/ground.png");
    wall = LoadTexture("Assets/Grass_04.png");
    int temp[HEIGHT][WIDTH] = {
        {1,1,1,1,0,0,1,1,1,1},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {1,1,1,1,0,0,1,1,1,1},
    };
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            map[i][j] = temp[i][j];
        }
    }
}


void Map::Draw(){
    for(int i = 0; i < HEIGHT;i++){
        for(int j = 0; j < WIDTH; j++){
            int x = j*tileSize;
            int y = i*tileSize;
            if(map[i][j] == 0){
                DrawTexturePro(
                    ground,
                    Rectangle{
                     0, 0, 
                     (float)ground.width,
                     (float)ground.height
                    },
                    Rectangle{
                        (float)x,
                        (float)y,
                        (float)tileSize,
                        (float)tileSize
                    },
                    Vector2{0, 0},
                    0.0f,
                    WHITE
                );
            }
            else{
                DrawTexturePro(
                    wall,
                   Rectangle{
                     0, 0,
                     (float)wall.width,
                     (float)wall.height
                   } ,
                   Rectangle{
                    (float)x,
                    (float)y,
                    (float)tileSize,
                    (float)tileSize
                   },
                   Vector2{0, 0},
                   0.0f,
                   WHITE
                );
            }
        }
    }
}

Map::~Map(){
    UnloadTexture(ground);
    UnloadTexture(wall);
}