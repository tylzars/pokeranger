#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020346f0.h"
#include "main/code_02044af8.h"

struct Unk02045748C {
    /* 0x00 */ u16 mPart;
    /* 0x02 */ u8 pad_02[2];
    /* 0x04 */ s32 mSpacing;
    /* 0x08 */ s32 mScale;
};

struct Unk02045748E {
    /* 0x00 */ s32 mExtent;
    /* 0x04 */ s32 mSpacing;
};

struct Unk02045748D {
    /* 0x00 */ u16 mSegmentCount;
    /* 0x02 */ u8 mFlags;
    /* 0x03 */ u8 pad_03[5];
    /* 0x08 */ const Unk02045748C *mSegmentDefs;
    /* 0x0c */ Unk02045748E *mHitAreaDefs;
};

struct Unk02045748B {
    Unk02045748B();
    ~Unk02045748B();

    /* 0x00 */ Billboard *mBillboard;
    /* 0x04 */ u8 **mDataTable;
    /* 0x08 */ u8 pad_08[2];
    /* 0x0a */ s16 mAnimId;
    /* 0x0c */ s16 mPrevAnimId;
    /* 0x0e */ s16 mFrameIndex;
    /* 0x10 */ s16 mPrevFrameIndex;
    /* 0x12 */ u8 pad_12[6];
    /* 0x18 */ s32 mFrameFraction;
    /* 0x1c */ u8 pad_1c[0xc];
};

struct Unk02045748 {
    Unk02045748(UnkStruct_020346f0 *b, s32 c);
    static void *operator new(unsigned long a) {
        return AllocSegmentChain(a);
    }

    /* 0x000 */ const Unk02045748D *mData;
    /* 0x004 */ UnkStruct_020346f0 *mOwner;
    /* 0x008 */ Billboard *mBillboards[10];
    /* 0x030 */ u8 *mAnimations[2][4];
    /* 0x050 */ u16 mDistanceMoved;
    /* 0x052 */ u16 mUnk_52;
    /* 0x054 */ Vec3 mLastOwnerPos;
    /* 0x060 */ u8 pad_60[4];
    /* 0x064 */ u8 mTrailHead;
    /* 0x065 */ u8 mFlags;
    /* 0x066 */ u8 mAnimSet;
    /* 0x067 */ u8 mHitTargetMask;
    /* 0x068 */ s32 mHitTypeBits;
    /* 0x06c */ s32 mHitAreaIds[32];
    /* 0x0ec */ u8 pad_ec[0x214 - 0xec];
    /* 0x214 */ Unk02045748B mSegments[10];
};
