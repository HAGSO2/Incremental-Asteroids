#include "GameObjects/Projectile.h"

Projectile::Projectile(Vector2 pos, Vector2 direction) : GameObject2D(GL_PROJECTILE, pos), direction(direction)
{
    AddRenderer(new Shape2D(S_CIRCLE, PURPLE, 10));
    AddCollider2D(C_CIRCLE);
};

bool Projectile::UpdateObject(double deltaTime, Rectangle scene)
{
    float x = direction.x * PROYECTILE_SPEED * deltaTime;
    float y = direction.y * PROYECTILE_SPEED * deltaTime;
    return Move({x, y}, scene);
}

Laser::Laser(Transform2D *t, float length, float thickness) : GameObject2D(GL_LASER, t)
{
    AddRenderer(new Shape2D(Vector2{length, 0}, thickness, RED));
    AddColliderFromRenderer(C_LINE);
};