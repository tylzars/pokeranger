#pragma once

#include "types.h"

struct Unk0206fa94B {
    /* 00 */ u8 pad_00[0x40];
};

// A view of the eight flying effects and the count of arrivals not yet taken.
struct FlyingEffectSet {
    /* 00 */ u8 pad_00[4];
    /* 04 */ s32 mArrivedCount;
    /* 08 */ Unk0206fa94B mEffects[8];
};

s32 func_0206fc5c(Unk0206fa94B *a);

void UpdateFlyingEffects(FlyingEffectSet *flyingEffects);
s32 TryTakeArrivedEffect(FlyingEffectSet *flyingEffects);
