#pragma once
#include "EngineObjects/GameObject.h"
#include "Scenes/Gameplay_definitions.h"

class Projectile : public GameObject2D
{
    Vector2 direction;

public:
    Projectile(Vector2 pos, Vector2 direction);
    ~Projectile() = default;
    void InitializeObject() override {};
    bool UpdateObject(double deltaTime, Rectangle scene) override;
};

class Laser : public GameObject2D
{
public:
    Laser(Transform2D *t);
    ~Laser() = default;
    void InitializeObject() override {};
    bool UpdateObject(double deltaTime, Rectangle scene) override { return true; };
};