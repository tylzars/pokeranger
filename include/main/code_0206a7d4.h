#pragma once

#include "types.h"
#include "main/code_02007818.h"
#include "main/code_0206549c.h"

#define EFFECT_EMIT_NONE 0
#define EFFECT_EMIT_SINGLE 1
#define EFFECT_EMIT_RING 2
#define EFFECT_EMIT_ALL_AROUND 3
#define EFFECT_EMIT_SINGLE_4 4
#define EFFECT_EMIT_UPWARD 5
#define EFFECT_EMIT_JITTERED 6
#define EFFECT_EMIT_FAN_NARROW 7
#define EFFECT_EMIT_FAN_MEDIUM 8
#define EFFECT_EMIT_FAN_WIDE 9
#define EFFECT_EMIT_SINGLE_10 10
#define EFFECT_EMIT_FALLING 11
typedef struct Unk0206a7d4B {
    /* 00 */ u32 mUnk_00_0 : 19;
    /* 00 */ u32 mUnk_00_19 : 5;
    /* 00 */ u32 mUnk_00_24 : 8;
    /* 04 */ u8 pad_04[0x28];
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 pad_2d[2];
    /* 2f */ u8 mEmitPattern;
    /* 30 */ u8 pad_30[8];
    /* 38 */ u32 mUnk_38_0 : 22;
    /* 38 */ u32 mUnk_38_22 : 7;
    /* 38 */ u32 mUseSoundQueue : 1;
    /* 38 */ u32 mUnk_38_30 : 2;
    /* 3c */ u8 pad_3c[2];
    /* 3e */ u16 mEndSoundId;
} Unk0206a7d4B;

// One spawned effect id: the slot its effect objects are made from
typedef struct EffectEmitter {
    /* 00 */ u16 mEffectId;
    /* 02 */ u16 mAliveFrames;
    /* 04 */ Vec3 mPos;
    /* 10 */ Vec3 mOffset;
    /* 1c */ Vec3 mVelocity;
    /* 28 */ u8 pad_28[0x2];
    /* 2a */ u16 mLifeFrameCount;
    /* 2c */ u8 pad_2c[0x2];
    /* 2e */ u16 mTargetMask;
    /* 30 */ s32 mAngle;
    /* 34 */ s16 mScaleX;
    /* 36 */ s16 mScaleY;
    /* 38 */ s16 mScaleZ;
    /* 3a */ u8 mUnk_3a;
    /* 3b */ u8 pad_3b[2];
    /* 3d */ u8 mEmitPattern : 4;
    /* 3d */ u8 mEndKind : 3;
    /* 3d */ u8 mUseAngle : 1;
    /* 3e */ u8 mAlphaMax : 5;
    /* 3e */ u8 mHidden : 1;
    /* 3e */ u8 mHitAreaDisabled : 1;
    /* 3e */ u8 mCullDisabled : 1;
    /* 3f */ u8 pad_3f;
    /* 40 */ u8 mUnk_40;
    /* 41 */ u8 mUnk_41_0 : 7;
    /* 41 */ u8 mUseSoundQueue : 1;
    /* 42 */ s16 mPlayRate;
    /* 44 */ u16 mEndSoundId;
    /* 46 */ u8 pad_46[0x2];
    /* 48 */ s32 mPlayingSoundId;
    /* 4c */ s32 mSerial;
    /* 50 */ Unk02003260G mOwner;
    /* 58 */ s32 mManager;
    /* 5c */ void (*mHitCallback)(struct Unk0206549c *, struct Unk0206549c *);
} EffectEmitter;

void InitEffectEmitter(s32 manager, u32 effectId, Unk02003260A *owner, u16 targetMask, u16 strength,
                       EffectEmitter *emitter, Unk0206a7d4B *request);
