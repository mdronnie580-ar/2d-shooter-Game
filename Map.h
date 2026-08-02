#pragma once 
#include<iostream>
#include "raylib.h"
class Map{
    private:
        static const int WIDTH = 10;
        static const int HEIGHT = 8;
        static const int tileSize = 74;
        int map[HEIGHT][WIDTH];
        Texture2D ground;
        Texture2D wall;

    
    public:
        Map();
        ~Map();
        void Draw();
};