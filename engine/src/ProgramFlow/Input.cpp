#include "ProgramFlow/Input.h"

void InputMemory::AddKey(int k){
    if(keyboard[k] == 0)
        keyChanges.push_back(k);
    keyboard[k] = 1;
}