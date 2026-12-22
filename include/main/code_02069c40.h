#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_0206f4cc.h"

struct SequenceEmitterView {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk0206f9a0 *mSequence;
    /* 0x08 */ u8 pad_08[0x32];
    /* 0x3a */ u8 mStrength;
    /* 0x3b */ u8 pad_3b[3];
    /* 0x3e */ u8 mUnk_3e;
};

extern Unk0206f4cc *data_020f471c;

int StartEffectSequenceById(void *manager, u32 effectId, Unk02003260A *owner, u8 hitTargets,
                            SequenceEmitterView *emitter);
