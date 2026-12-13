#include <raylib.h>
#include <raymath.h>
#include "GameObjects/Asteroid.h"

float Asteroid::BASE_SPEED = DEFAULT_SPEED;
Vector2 Asteroid::CENTER_POSITION = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};

Asteroid::Asteroid(float speed, Vector2 initpos, Vector2 scale) : GameObject2D(GL_ASTEROID, initpos, 0, scale), speed(speed)
{
    AddRenderer(new Shape2DLined(S_CIRCLE, BLACK, scale.x, WHITE, 1));
    AddCollider2D(C_CIRCLE);
};

bool Asteroid::UpdateObject(double deltaTime, Rectangle scene)
{
    Vector2 direction = Vector2Subtract(CENTER_POSITION, GetPosition());

    direction = Vector2Normalize(direction);

    direction.x = direction.x * (BASE_SPEED + speed) * deltaTime;
    direction.y = direction.y * (BASE_SPEED + speed) * deltaTime;

    return Move(direction, scene);
}