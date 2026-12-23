#pragma once

#include "types.h"

class Character;

BOOL IsCharacterHandleValid(void *self);

struct CharacterHandle {
    Character *GetCharacter() {
        return IsCharacterHandleValid(this) ? mCharacter : NULL;
    }

    /* 0x0 */ Character *mCharacter;
    /* 0x4 */ u32 mSerial;
};

struct ClearedCharacterHandle : CharacterHandle {
    ClearedCharacterHandle();
};
