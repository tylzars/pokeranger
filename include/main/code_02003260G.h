#pragma once

#include "types.h"

class Character;

struct CharacterHandle {
    /* 0x0 */ Character *mCharacter;
    /* 0x4 */ u32 mSerial;
};

struct ClearedCharacterHandle : CharacterHandle {
    ClearedCharacterHandle();
};
