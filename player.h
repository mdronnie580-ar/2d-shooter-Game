#pragma once
#include<iostream>
#include "raylib.h"

class Player{
    private:
        Texture2D texture;
        float x, y;
        float width,  height;
        float speed;
        float rotation;

    public:
        Player(float startX, float startY);
        // ~Player();

        void Update();
        void Draw();

        float GetX() const;
        float GetY() const;
        float GetRotation() const;
        Rectangle GetRect() const;
};