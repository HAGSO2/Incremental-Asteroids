#include "GameObjects/Projectile.h"

bool Projectile::HOMING = false;
vector<GameObject2D *> *Projectile::HOMING_DIRECTIONS = nullptr;

Projectile::Projectile(Vector2 pos, Vector2 direction) : GameObject2D(GL_PROJECTILE, pos, 0, Vector2{PROYECTILE_SIZE,PROYECTILE_SIZE}), direction(direction), target(nullptr)
{
    AddRenderer(new Shape2D(S_CIRCLE, PURPLE, PROYECTILE_SIZE));
    AddCollider2D(C_CIRCLE);
    if (HOMING && HOMING_DIRECTIONS->size() > 0)
    {
        int selected_index = rand() % static_cast<int>(HOMING_DIRECTIONS->size());
        target = HOMING_DIRECTIONS->at(selected_index);
    }
};

bool Projectile::UpdateObject(double deltaTime, Rectangle scene)
{
    if (HOMING && HOMING_DIRECTIONS->size() > 0)
    {
        Vector2 obj_pos = target->GetPosition();
        direction.x = obj_pos.x - transform->position.x;
        direction.y = obj_pos.y - transform->position.y;
    }
    float x = direction.x * PROYECTILE_SPEED * deltaTime;
    float y = direction.y * PROYECTILE_SPEED * deltaTime;
    return Move({x, y}, scene);
}

Laser::Laser(Transform2D *t, float length, float thickness) : GameObject2D(GL_LASER, t)
{
    AddRenderer(new Shape2D(Vector2{length, 0}, thickness, RED));
    AddColliderFromRenderer(C_LINE);
};

Shield::Shield(Vector2 pos, float radius) : GameObject2D(GL_UNBREAKABLE, pos, 0, Vector2{radius, radius})
{
    AddRenderer(new Shape2DLined(S_CIRCLE, GRAY, radius, WHITE, 1));
    AddCollider2D(C_CIRCLE);
}