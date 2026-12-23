#pragma once

#include "types.h"

class Character;

struct CharacterHandle {
    /* 0x0 */ Character *mCharacter;
    /* 0x4 */ u32 mSerial;
};

struct Unk02003ca0 : public CharacterHandle {
    Unk02003ca0();
};
