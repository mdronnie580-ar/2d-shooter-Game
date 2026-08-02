#include "Bullet.h"

Bullet::Bullet(){
    x = 0.0f;
    y = 0.0f;
    radius = 3.0f;
    dirX = 0.0f;
    dirY = 0.0f;
    speed = 500.0f;
    active = false;
}

void Bullet::Shoot(float startX, float startY, float dx, float dy){
    x = startX;
    y = startY;

    dirX = dx;
    dirY = dy;

    active = true;
}

void Bullet::Update(){
    if (!active)
        return;

    x += dirX * speed * GetFrameTime();
    y += dirY * speed * GetFrameTime();

    if (x < 0 ||
        x > GetScreenWidth() ||
        y < 0 ||
        y > GetScreenHeight())
    {
        active = false;
    }
}


void Bullet::Draw(){
    if (!active)
        return;

    DrawCircle(x, y, radius, BLACK);
}

// check bullet is active or not
bool Bullet::IsActive() const{
    return active;
}
// get bullet x position
float Bullet::GetX() const{
    return x;
}
// get bullet y position
float Bullet::GetY() const{
    return y;
}
// get bullet radius;
float Bullet::GetRadius() const{
    return radius;
}
// deactivate bullet;
void Bullet::Deactivate(){
    active = false;
}