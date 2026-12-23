#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct LineCharacter {
    LineCharacter() {
        mCharacter.mCharacter = 0;
    }
    /* 0x00 */ CharacterHandle mCharacter;
    /* 0x08 */ u8 mLoopCountOrTimer;
    /* 0x09 */ u8 mRepeatsRemaining;
    /* 0x0a */ u8 mLoopCharacterCount;
    /* 0x0b */ u8 pad_0b;
};

struct Unk02026ff0 {
    /* 0x0000 */ u8 pad_0000[0x4cb8];
    /* 0x4cb8 */ LineCharacter mUnk_4cb8[10];
    /* 0x4d30 */ LineCharacter mUnk_4d30[10];
};

struct CaptureLine;

void RemoveLineCharacter(CaptureLine *line, void *character);
