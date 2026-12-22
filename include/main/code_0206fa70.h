#pragma once

#include "types.h"

struct Unk0206fa94B {
    /* 00 */ u8 pad_00[0x40];
};

// A view of the eight flying effects and the count of arrivals not yet taken.
struct Unk0206fa94 {
    /* 00 */ u8 pad_00[4];
    /* 04 */ s32 mArrivedCount;
    /* 08 */ Unk0206fa94B mEffects[8];
};

// Declared here until the code that defines it is added.
s32 func_0206fc5c(Unk0206fa94B *a);

void func_0206fa94(Unk0206fa94 *flyingEffects);
s32 func_0206fab8(Unk0206fa94 *flyingEffects);
