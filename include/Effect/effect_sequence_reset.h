#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"

// A running effect sequence script, which spawns effects over time.
struct EffectSequence {
    EffectSequence();

    /* 00 */ u8 *mScript;
    /* 04 */ u16 mCommandIndex;
    /* 06 */ u16 mWaitTimer;
    /* 08 */ u16 mLoopsRemaining;
    /* 0a */ u16 mLoopStartIndex;
    /* 0c */ u8 mFlags;
    /* 0d */ u8 mHitTargetMask;
    /* 0e */ u8 mHitStrength;
    /* 0f */ u8 pad_0f;
    /* 10 */ Vec3 mPosition;
    /* 1c */ Vec3 mVelocity;
    /* 28 */ s32 mEffectId;
    /* 2c */ s32 mEffectAngle;
    /* 30 */ CharacterHandle mOwner;
};

void ResetEffectSequence(EffectSequence *sequence);
