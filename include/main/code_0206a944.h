#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_02064824.h"
#include "main/code_0206a7d4.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bfc.h"

typedef struct Unk0206a944B {
    /* 00 */ u32 mUnk_00_0 : 11;
    /* 00 */ u32 mUnk_00_11 : 4;
    /* 00 */ u32 mMoveKind : 4;
    /* 00 */ u32 mUnk_00_19 : 13;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mHitOffsetX;
    /* 0a */ s16 mHitOffsetZ;
    /* 0c */ u8 pad_0c[0x21];
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 pad_2e[1];
    /* 2f */ u8 mEmitPattern;
    /* 30 */ u8 pad_30[4];
    /* 34 */ u16 mTrailEffectId;
    /* 36 */ u16 mEndEffectId;
    /* 38 */ u32 mEndHitEffectId : 11;
    /* 38 */ u32 mUnk_38_11 : 21;
} Unk0206a944B;

typedef struct Unk0206a944C {
    /* 00 */ u32 mUnk_00_0 : 11;
    /* 00 */ u32 mLifeFrameCount : 12;
    /* 00 */ u32 mColorAnimId : 5;
    /* 00 */ u32 mOptionBits : 4;
    /* 04 */ u16 mStartAlpha : 5;
    /* 04 */ u16 mFadeDelayFrameCount : 11;
    /* 06 */ u16 mEndAlpha : 5;
    /* 06 */ u16 mFadeFrameCount : 11;
    /* 08 */ u32 mDepthLayer : 7;
    /* 08 */ u32 mStartSizePercent : 12;
    /* 08 */ u32 mEndSizePercent : 12;
    /* 08 */ u32 mCullDisabled : 1;
    /* 0c */ u32 mResizeFrameCount : 11;
    /* 0c */ u32 mHitExtentPercent : 10;
    /* 0c */ u32 mHitHoleExtentPercent : 10;
    /* 0c */ u32 mUnk_0c_31 : 1;
    /* 10 */ s16 mSpinSpeed;
    /* 12 */ u8 mResizeKind : 4;
    /* 12 */ u8 mEndKind : 4;
    /* 13 */ u8 mSpinKind : 4;
    /* 13 */ u8 mUnk_13_4 : 4;
} Unk0206a944C;

typedef struct Unk0206a944 {
    /* 00 */ Unk0206549cB *mHitAreas;
    /* 04 */ Unk0206a318B *mEmitters;
    /* 08 */ Unk020655e0B *mFreeList;
    /* 0c */ Unk020655e0B *mActiveList;
    /* 10 */ u8 pad_10[0xa];
    /* 1a */ u16 mEmitterCount;
    /* 1c */ u8 pad_1c[2];
    /* 1e */ u16 mFreeCount;
    /* 20 */ Unk020b2bfc *mRandom;
    /* 24 */ u8 pad_24[4];
    /* 28 */ EffectFileCache *mFileCache;
} Unk0206a944;

Unk020655e0B *SpawnEmitterEffect(Unk0206a944 *manager, Unk0206a318B *emitter);
