#pragma once

#include "types.h"

class Character;
class Pokemon;
struct CharacterHandle;

BOOL IsCharacterHandleValid(CharacterHandle *handle);

struct CharacterHandle {
    Character *GetCharacter() {
        return IsCharacterHandleValid(this) ? mCharacter : NULL;
    }
    Pokemon *GetPokemon() {
        return (Pokemon *) GetCharacter();
    }

    /* 0x0 */ Character *mCharacter;
    /* 0x4 */ u32 mSerial;
};

struct ClearedCharacterHandle : CharacterHandle {
    ClearedCharacterHandle() {
        mCharacter = 0;
    }
};
