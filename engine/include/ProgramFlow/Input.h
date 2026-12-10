#pragma once

#include <vector>
#include <raylib.h>
#include <stdint.h>

struct InputMemory{
    uint8_t keyboard[348];
    std::vector<int> keyChanges;

    Vector2 mousePosition;

    void AddKey(int k);
};