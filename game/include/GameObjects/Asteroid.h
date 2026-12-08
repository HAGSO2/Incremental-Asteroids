#pragma once
#include "EngineObjects/GameObject.h"
#include "Scenes/Gameplay_definitions.h"

class Asteroid : public GameObject2D
{
    float speed;
    //TODO: Make this static, as all asteroids will have the same center position, which is the center of the screen. Or get it from anywhere else.
    Vector2 centerposition;

public:
    Asteroid(float speed, Vector2 center, Vector2 initpos, Vector2 scale);
    ~Asteroid() = default;
    void InitializeObject() override {};
    bool UpdateObject(double deltaTime, Rectangle scene) override;
};