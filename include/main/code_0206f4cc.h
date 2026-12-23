#pragma once

#include "types.h"
#include "main/code_0206f9a0.h"
#include "main/code_020b4f84.h"

struct Unk02003260A;

#define EFFECT_SEQUENCE_COUNT 4
struct EffectSequencePool {
    /* 0x000 */ EffectSequence mSequences[4];
    /* 0x0e0 */ DataFile *mScriptTable;
    /* 0x0e4 */ void *mScriptFile;
};

EffectSequence *StartEffectSequence(EffectSequencePool *pool, u32 scriptId, u8 hitMask, u8 hitStrength,
                                    Unk02003260A *owner);
