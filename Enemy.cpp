#include "Enemy.h"

Enemy::Enemy(float startX, float startY){
    texture = LoadTexture("Assets/demon.png");

    x = startX;
    y = startY;

    width = 64;
    height = 64;

    speed = 50.0f;

    alive = true;
}

// Enemy::~Enemy(){
//     UnloadTexture(texture);
// }

void Enemy::Update(){
    if(!alive)
        return;

    // move left
    x -= speed * GetFrameTime();

    // Enemy appear again on the right.
    if(x + width < 0){
        x = GetScreenWidth() + GetRandomValue(50, 250);
        y = GetRandomValue(50, GetScreenHeight() - 70);
    }
}

void Enemy::Draw(){
    if(!alive)
        return;

    DrawTexturePro(
        texture,
        Rectangle{
            0,
            0,
            (float)64,
            (float)64
        },
        Rectangle{
            x,
            y,
            width,
            height
        },
        Vector2{
            width / 2,
            height / 2
        },
        270,
        WHITE
    );
}

bool Enemy::IsAlive() const{
    return alive;
}

void Enemy::Kill(){
    alive = false;
}

Rectangle Enemy::GetRect() const{
    return Rectangle{
        x - width / 2,
        y - height / 2,
        width,
        height
    };
}

float Enemy::GetX() const
{
    return x;
}

float Enemy::GetY() const
{
    return y;
}