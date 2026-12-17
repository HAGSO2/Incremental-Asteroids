#pragma once

#include <raylib.h>
#include <string>
#include <stdint.h>
#include <cmath>
#include "EngineObjects/Transform2D.h"

class MultiTexture
{
    std::string AssetImage;
    Transform2D *transform;
    uint8_t hyerachialTransform = 0; // 0: No parent, 1: Has parent
    Texture2D texture;
    Vector2 offset;
    int rep[2];
    Color color;
    float alpha;
    float speed;

public:
    MultiTexture(std::string asset, Color c, Vector2 position = {0, 0}, float rotation = 0, Vector2 scale = {1, 1});
    MultiTexture(std::string asset, Color c, Transform2D *t);
    ~MultiTexture();
    void Initialize(int screen[2]);
    void SetAlpha(float a) { alpha = a; }
    void SetSpeed(float s) { speed = s; }
    void Draw();
    void Update(double deltaTime);
    void Unload();
};