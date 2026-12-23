#pragma once

#include "types.h"
#include "main/code_0206f064.h"

struct Unk02024a4c;
struct Unk020655e0;
class EffectControl;

struct Unk0206e77c {
    /* 0x00 */ u16 mEffectId;
    /* 0x02 */ u8 pad_02[2];
    /* 0x04 */ u8 **mSequence;
    /* 0x08 */ u8 pad_08[8];
    /* 0x10 */ s32 mPolygonEffectId;
    /* 0x14 */ u8 pad_14[0x2a];
    /* 0x3e */ u8 mAlphaMax : 5;
    /* 0x3e */ u8 mHidden : 1;
    /* 0x3e */ u8 mHitAreaDisabled : 1;
    /* 0x3e */ u8 mCullDisabled : 1;
    /* 0x3f */ u8 pad_3f[9];
    /* 0x48 */ s32 mPlayingSoundId;
    /* 0x4c */ s32 mSerial;
    /* 0x50 */ s32 mOwner;
    /* 0x54 */ u8 mUnk_54[0x8];
    /* 0x5c */ void (*mHitCallback)(Unk02024a4c *, Unk020655e0 *);
};

class HitAreaPool;
struct Unk02048accH;

class Unk020519ccH {
public:
    Unk020519ccH(s32 a, s32 b, s32 c, HitAreaPool *d);
    ~Unk020519ccH();

    /* 0000 */ HitAreaPool *mHitAreas;
    /* 0004 */ Unk0206e77c *mEmitters;
    /* 0008 */ EffectControl *mUnk_0008;
    /* 000c */ EffectControl *mActiveList;
    /* 0010 */ EffectControl *mLastActive;
    /* 0014 */ s32 mFindMatchIndex;
    /* 0018 */ u16 mEffectCount;
    /* 001a */ u16 mEmitterCount;
    /* 001c */ u16 mSpawnRequestCount;
    /* 001e */ u16 mFreeCount;
    /* 0020 */ Unk02048accH *mRandom;
    /* 0024 */ EffectFileStore mFileCache;
};

void ReleaseEffectEmitter(Unk0206e77c *emitter);
