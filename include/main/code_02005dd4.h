#pragma once

#include "types.h"
#include "main/code_02002398.h"

class CharacterClear : public Character {
public:
    CharacterClear(Map *b) : Character(b) {}
    virtual ~CharacterClear();
};
