#pragma once

#include "types.h"

struct Unk02003260A;
class UnkStruct_02007bc4;

// mKind values of a party member
#define PARTY_MEMBER_POKEMON 1
#define PARTY_MEMBER_PLAYER 2
struct Unk02017a30I {
    /* 0x00 */ s16 mUnk_00;
    /* 0x02 */ s16 mUnk_02;
};

struct Unk02017a30J {
    /* 0x00 */ s16 mUnk_00;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 pad_03;
};

struct TrailPoint {
    /* 0x00 */ TrailPoint *mOlder;
    /* 0x04 */ TrailPoint *mNewer;
    /* 0x08 */ u32 mSerial;
    /* 0x0c */ Vec3 mPosition;
    /* 0x18 */ s32 mStepLength;
    /* 0x1c */ s32 mHeadDistance;
    /* 0x20 */ u8 mFlags;
    /* 0x21 */ u8 pad_21[0x3];
};

struct Unk02017450B {
    /* 0x00 */ Vec3 mUnk_00;
};

struct Unk02017450A {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ Unk02017450B mUnk_0c;
    /* 0x18 */ s32 mUnk_18;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s16 mUnk_24;
    /* 0x26 */ s16 mUnk_26;
    /* 0x28 */ s16 mUnk_28;
    /* 0x2a */ u8 mUnk_2a;
    /* 0x2b */ u8 pad_2b;
    /* 0x2c */ s32 mUnk_2c;
};

struct Unk020175a8B {
    /* 0x00 */ u16 mUnk_00[6];
};

struct Unk020175a8C {
    union {
        /* 0x00 */ s32 mUnk_00;
        /* 0x00 */ s16 mUnk_00s[2];
    };
    /* 0x04 */ s32 mUnk_04;
};

struct Unk020175a8A {
    /* 0x00 */ s16 mUnk_00;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ Unk020175a8B mUnk_0c;
    /* 0x18 */ Unk02017450B mUnk_18;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ Unk020175a8C mUnk_28;
};

union Unk02017a30D {
    /* 0x00 */ Unk02017450A mUnk_00;
    /* 0x00 */ Unk020175a8A mUnk_00B;
};

struct Unk02017a30E {
    /* 0x00 */ UnkStruct_02007bc4 *mUnk_00;
    /* 0x04 */ u32 mUnk_04;
};

struct TrailTarget {
    /* 0x00 */ TrailPoint *mPoint;
    /* 0x04 */ u32 mSerial;
    /* 0x08 */ u8 mHasPosition;
    /* 0x09 */ u8 pad_09[0x3];
    /* 0x0c */ s32 mHeadDistance;
    /* 0x10 */ Vec3 mPosition;
};

struct Unk02017a30G {
    /* 0x00 */ Unk02017a30D mUnk_00;
    /* 0x30 */ u8 mUnk_30;
    /* 0x31 */ u8 mUnk_31;
    /* 0x32 */ u8 pad_32[0x2];
};

struct PartyMember {
    /* 0x00 */ s32 mKind;
    /* 0x04 */ Unk02017a30E mCharacter;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ TrailTarget mTrailTarget;
    /* 0x30 */ u8 mUnk_30;
    /* 0x31 */ u8 mRecalled;
    /* 0x32 */ u8 mSnapToHead;
    /* 0x34 */ Unk02017a30G mUnk_34;
};

struct Party {
    void func_02016048(s32 b);
    Vec3 func_020160c0(s32 b);
    s32 func_02016144(s32 b);
    s32 func_020161f4(s32 b);
    s32 func_0201625c(s32 b, Vec3 *c);
    s32 func_02016270(s32 b, Vec3 *c);
    void CutTrailLoops();
    s32 InsertPlayerMember(Unk020175a8A *b, u16 c, s32 d);
    void AssignMemberIndices();
    /* 0x00 */ u32 mPlayerIndex;
    /* 0x04 */ Vec3 mPosition;
    /* 0x10 */ Vec3 mUnk_10;
    /* 0x1c */ s32 mSpacing;
    /* 0x20 */ u32 mMemberCount;
    /* 0x24 */ PartyMember mMembers[24];
    /* 0x9e4 */ s32 mUnk_9e4;
    /* 0x9e8 */ s32 mStillFrames;
    /* 0x9ec */ s32 mUnk_9ec;
    /* 0x9f0 */ s32 mUnk_9f0;
    /* 0x9f4 */ s32 mUnk_9f4;
    /* 0x9f8 */ s16 mTrailHeadIndex;
    /* 0x9fa */ s16 mTrailTailIndex;
    /* 0x9fc */ s32 mTrailSerial;
    /* 0xa00 */ TrailPoint mTrail[64];
    /* 0x1300 */ s8 mTrailLinks[64];
};

s32 func_02017a30(Party *party, u32 index);
s32 IsPartnerMember(Party *party, u32 index);
