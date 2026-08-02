#pragma once

#include "raylib.h"

class Enemy{
    private:
        Texture2D texture;

        float x, y;
        float width, height;
        float speed;
        bool alive;

    public:
        Enemy(float startX, float startY);
        // ~Enemy();

        void Update();
        void Draw();
        
        bool IsAlive() const;
        void Kill();
        Rectangle GetRect() const;
        float GetX() const;
        float GetY() const;
};