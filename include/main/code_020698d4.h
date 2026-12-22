#pragma once

#include "main/code_020697bc.h"
#include "main/code_02067cf4.h"
#include "main/code_02007818.h"
#include "main/code_020b11c4.h"
#include "main/code_020655e0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e77c.h"

typedef struct EffectReqCsvRowView {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ s32 mHitTypeBits;
    /* 08 */ u8 mUnk_08[0x2c - 8];
    /* 2c */ u8 mStrength;
    /* 2d */ u8 mUnk_2d[0x3c - 0x2d];
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u16 mUnk_3e;
} EffectReqCsvRowView;

typedef struct EffectEmitterView {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ s32 mPosX;
    /* 08 */ s32 mPosY;
    /* 0c */ s32 mPosZ;
    /* 10 */ s32 mPolygonEffectId;
    /* 14 */ u8 mUnk_14[0x3a - 0x14];
    /* 3a */ u8 mStrength;
    /* 3b */ u8 mUnk_3b[5];
    /* 40 */ u8 mUnk_40;
    /* 41 */ u8 mUnk_41_0 : 7;
    /* 41 */ u8 mUnk_41_7 : 1;
    /* 42 */ u8 mUnk_42[2];
    /* 44 */ u16 mUnk_44;
    /* 46 */ u8 mUnk_46[2];
    /* 48 */ s32 mUnk_48;
    /* 4c */ u8 mUnk_4c[4];
    /* 50 */ Unk02003260G mOwner;
    /* 58 */ s32 mManager;
} EffectEmitterView;

typedef struct Unk020698d4_R : public Unk02067cf4 {
    /* 08 */ Vec3 mUnk_08;
} Unk020698d4_R;

s32 func_020b11c4(void);
BOOL StopLowPriorityEffect(Unk020698d4 *manager, u32 priority);
void StopOwnerEffectsByIds(Unk020698d4 *manager, s32 id0, s32 id1, s32 id2, s32 id3, s32 id4, s32 owner);
BOOL CreateJaggedBeamEffect(s32 manager, s32 effectId, Unk02003260A *owner, Vec3 *position, Vec3 *direction,
                            s32 lifetime, u16 hitTargets, EffectEmitterView *emitter, EffectReqCsvRowView *request);
s16 GetBeamWidthByKind(s32 kind);
