#pragma once

#include "types.h"
#include "main/code_0201c184.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"
#include "main/code_020f4730.h"
#include "main/code_020b2bfc.h"
#include "main/code_02053f40.h"
#include "main/code_02053f70.h"
#include "main/code_02007048.h"
#include "main/code_02067a20.h"
#include "main/code_020b20e8.h"
#include "main/code_0206f0a8.h"
#include "main/code_0206f4cc.h"
#include "main/code_0206fa4c.h"

class MapBase {
public:
    virtual ~MapBase();
};

struct Unk02048accH : public RandomState {
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    Unk02048accH();
};

struct ShadowMgr : public Unk020f4730 {
    ShadowMgr();
    ~ShadowMgr();
};

struct GenePick {
    /* 0x00 */ u16 mPokemonId;
    /* 0x02 */ u16 mWeight;
    /* 0x04 */ u8 pad_04[0x4];
};

struct GeneListEntry {
    /* 0x00 */ s32 mGeneId;
    /* 0x04 */ GenePick *mPicks;
    /* 0x08 */ u8 mCanRepick;
    /* 0x09 */ u8 pad_09[0x1];
    /* 0x0a */ u8 mUnk_0a;
    /* 0x0b */ u8 mTideCondition;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mStatCondition;
    /* 0x0e */ u16 mDelaySeconds;
    /* 0x10 */ u16 mRequiredMetSeconds;
    /* 0x12 */ u16 mRequiredIndex;
    /* 0x14 */ u16 mCaptureGeneId;
    /* 0x16 */ u16 mFirstCaptureTypeId;
    /* 0x18 */ u16 mSecondCaptureTypeId;
    /* 0x1a */ u16 mThirdCaptureTypeId;
    /* 0x1c */ u16 mRequiredCaptureCount;
    /* 0x1e */ u8 mCaptureCountMode;
    /* 0x1f */ u8 pad_1f[0x3];
    /* 0x22 */ u16 mBlockGeneId;
    /* 0x24 */ u16 mBlockIndex;
    /* 0x26 */ u16 mRevokeGeneId;
    /* 0x28 */ u16 mRevokeIndex;
    /* 0x2a */ u8 mUnblocksWhenSuppressed;
    /* 0x2b */ u8 mUnrevokesWhenSuppressed;
};

struct GeneScore {
    /* 0x00 */ u16 mGeneId;
    /* 0x02 */ u16 mScore;
};

struct GeneList {
    GeneList();
    ~GeneList();

    /* 0x00 */ RandomState mRandom;
    /* 0x08 */ u8 *mFileData;
    /* 0x0c */ GeneListEntry *mGeneTable;
    /* 0x10 */ GeneScore *mScoreTable;
};

struct EffectColorAnimMgr : public EffectColorAnimPool {
    EffectColorAnimMgr();
    ~EffectColorAnimMgr();
};

struct EffectSoundQueue {
    EffectSoundQueue();
    ~EffectSoundQueue();

    /* 0x00 */ EffectSoundRequest mUnk_00[3];
};

struct EffectSequenceMgr : public EffectSequencePool {
    EffectSequenceMgr();
    ~EffectSequenceMgr();
};

struct Unk02048accO {
    /* 00 */ Condition mUnk_00[2];
};

struct Unk02048accN {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ Unk02048accO mUnk_14;
};
