#pragma once

#include <vector>
#include <raylib.h>
#include <stdint.h>

struct InputMemory{
    uint8_t keyboard[348];
    std::vector<int> keyChanges;

    void AddKey(int k);
};