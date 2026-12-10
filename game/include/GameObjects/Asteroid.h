#pragma once
#include "EngineObjects/GameObject.h"
#include "Scenes/Gameplay_definitions.h"

class Asteroid : public GameObject2D
{
    float speed;

public:
    static float BASE_SPEED;
    static Vector2 CENTER_POSITION;

    Asteroid(float speed, Vector2 initpos, Vector2 scale);
    ~Asteroid() = default;
    void InitializeObject() override {};
    bool UpdateObject(double deltaTime, Rectangle scene) override;

    static void Slow() { BASE_SPEED -= SPEED_SLOW; };
    static void Accelerate() { BASE_SPEED += SPEED_SLOW; };
};