#pragma once
#include "EngineObjects/GameObject.h"
#include "Scenes/Gameplay_definitions.h"

class Projectile : public GameObject2D
{
    static bool HOMING;
    static vector<GameObject2D *> *HOMING_DIRECTIONS;
    Vector2 direction;
    GameObject2D *target;

public:
    Projectile(Vector2 pos, Vector2 direction);
    ~Projectile() = default;
    void InitializeObject() override {};
    bool UpdateObject(double deltaTime, Rectangle scene) override;

    static void SetHomingShots(bool flick) { HOMING = flick; }
    static void SetHomingDirections(vector<GameObject2D *> *pointer) { HOMING_DIRECTIONS = pointer; }
};

class Laser : public GameObject2D
{
public:
    Laser(Transform2D *t, float length = 20.0f, float thickness = 1);
    ~Laser() = default;
    void InitializeObject() override {};
    bool UpdateObject(double deltaTime, Rectangle scene) override
    {
        renderer->UpdateObject(transform);
        return true;
    };
};

class Shield : public GameObject2D
{
public:
    Shield(Vector2 pos, float radius);
    ~Shield() = default;
    void InitializeObject() override {};
    bool UpdateObject(double deltaTime, Rectangle scene) override { return true; };
};