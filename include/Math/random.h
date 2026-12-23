#pragma once

#include "types.h"
#include "Memory/new_and_delete.h"

#define RANDOM_MULTIPLIER 0x5d588b65
struct RandomState {
    RandomState() {}
    RandomState(s32 seed) {
        mSeed = seed;
        mValue = seed;
    }

    /* 0x00 */ s32 mSeed;
    /* 0x04 */ u32 mValue;
};

u32 NextRandom(RandomState *random);

// A random number below limit, from two steps of the generator.
static inline s32 NextRandomBelow(RandomState *random, u32 limit) {
    u32 high;
    random->mValue *= RANDOM_MULTIPLIER;
    high = random->mValue;
    random->mValue *= RANDOM_MULTIPLIER;
    return ((u64) ((high & 0xffff0000) | (random->mValue >> 16)) * limit) >> 32;
}

u32 RandomBelow(RandomState *random, u32 limit, ...);

s32 RandomSigned(RandomState *random, s32 limit, ...);

struct SeededRandomState : public RandomState {
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    SeededRandomState();
};
