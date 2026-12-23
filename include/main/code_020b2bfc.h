#pragma once

#include "types.h"

#define RANDOM_MULTIPLIER 0x5d588b65
struct RandomState {
    RandomState() {}
    RandomState(s32 a) {
        mSeed = a;
        mValue = a;
    }

    /* 0x00 */ s32 mSeed;
    /* 0x04 */ u32 mValue;
};

u32 NextRandom(RandomState *random);
