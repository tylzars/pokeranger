#pragma once

#include "types.h"

struct Unk02006dbc;

class UnkStruct_020346f0;
struct Billboard;

struct SegmentDef {
    /* 00 */ u8 pad_00[4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[4];
};

struct Unk02044bd4E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct SegmentChainData {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[6];
    /* 08 */ SegmentDef *mSegmentDefs;
    /* 0c */ Unk02044bd4E *mUnk_0c;
};

struct SegmentAnimator {
    /* 00 */ Billboard *mUnk_00;
    /* 04 */ u8 pad_04[0x24];
};

// Chain of billboard segments placed along a ring of past positions.
struct Unk02044bd4 {
    /* 00 */ SegmentChainData *mUnk_00;
    /* 04 */ UnkStruct_020346f0 *mUnk_04;
    /* 08 */ struct Unk02006dbc *mBillboards[22];
    /* 60 */ s32 mUnk_60;
    /* 64 */ u8 mTrailHead;
    /* 65 */ u8 mUnk_65;
    /* 66 */ u8 pad_66[0x1];
    /* 67 */ u8 mUnk_67;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c[10];
    /* 94 */ Vec3 mTrailPoints[32];
    /* 214 */ SegmentAnimator mUnk_214[1];
};

Vec3 *func_02044bd4(Unk02044bd4 *chain);
Vec3 *func_02044bf0(Unk02044bd4 *chain, u32 stepsBack);
void PushOldestTrailPoint(Unk02044bd4 *chain, Vec3 *point);
void PushTrailPoint(Unk02044bd4 *chain, Vec3 *point);
void FillTrail(Unk02044bd4 *chain, Vec3 *point);
