#pragma once

#include "types.h"
#include "Effect/effect_sequence_reset.h"
#include "File/data_file_entry_get.h"

class Character;

#define EFFECT_SEQUENCE_COUNT 4
struct EffectSequencePool {
    /* 0x000 */ EffectSequence mSequences[4];
    /* 0x0e0 */ DataFile *mScriptTable;
    /* 0x0e4 */ void *mScriptFile;
};

EffectSequence *StartEffectSequence(EffectSequencePool *pool, u32 scriptId, u8 hitMask, u8 hitStrength,
                                    Character *owner);
