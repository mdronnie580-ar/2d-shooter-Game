#include "Player.h"

Player::Player(float startX, float startY){
    texture = LoadTexture("Assets/player1.png");

    x = startX;
    y = startY;

    width = 74;
    height = 74;

    speed = 250.0f;

    rotation = 0.0f;
}

// Player::~Player(){
//     UnloadTexture(texture);
// }

void Player::Update(){
    float dt = GetFrameTime();
    // for Up
    if(IsKeyDown(KEY_UP)){
        y -= speed * dt;
        rotation = 270;
    }

    // for Down
    if(IsKeyDown(KEY_DOWN)){
        y += speed * dt;
        rotation = 90;
    }

    // for Left
    if(IsKeyDown(KEY_LEFT)){
        x -= speed * dt;
        rotation = 180;
    }

    // for Right
    if(IsKeyDown(KEY_RIGHT)){
        x += speed * dt;
        rotation = 0;
    }

    // Keep player inside the window
    if(x < width / 2) x = width / 2;

    if(x > GetScreenWidth() - width / 2)  x = GetScreenWidth() - width / 2;

    if(y < height / 2) y = height / 2;

    if(y > GetScreenHeight() - height / 2) y = GetScreenHeight() - height / 2;
}

void Player::Draw(){
    DrawTexturePro(
        texture,
        Rectangle{
            0,
            0,
            (float)texture.width,
            (float)texture.height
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
        rotation,
        WHITE
    );
}
// get x position
float Player::GetX() const{
    return x;
}
//get y positon
float Player::GetY() const{
    return y;
}
// get player rotation
float Player::GetRotation() const{
    return rotation;
}
//get position , width, height;
Rectangle Player::GetRect() const{
    return Rectangle{
        x - width / 2,
        y - height / 2,
        width,
        height
    };
}