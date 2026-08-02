#pragma once

#include "raylib.h"

class Bullet{
    private:
        float x, y;
        float radius;

        float dirX;
        float dirY;

        float speed;
        bool active;

    public:
        Bullet();

        // shoot bullet
        void Shoot(float startX, float startY, float dx, float dy);

        void Update();
        void Draw();

        bool IsActive() const;
        float GetX() const;
        float GetY() const;
        float GetRadius() const;
        void Deactivate();
};