#pragma once

#include "types.h"
#include "Mission/mission_condition.h"
#include "Character/character_mgr.h"
#include "Graphics/shadow_mgr_class.h"
#include "Math/random_next.h"
#include "Camera/map_camera_class.h"
#include "Map/map_bg.h"
#include "Effect/polygon_effect_mgr.h"
#include "Memory/new_and_block_alloc.h"
#include "Effect/effect_color_anim.h"
#include "Effect/effect_sequence.h"
#include "Effect/effect_sound_queue_add.h"

class MapBase {
public:
    virtual ~MapBase();
};

struct SeededRandomState : public RandomState {
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    SeededRandomState();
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
    /* 0x0c */ u8 mRequiresCompe;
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

    /* 0x00 */ EffectSoundRequest mRequests[3];
};

struct EffectSequenceMgr : public EffectSequencePool {
    EffectSequenceMgr();
    ~EffectSequenceMgr();
};

struct MapFgmConditions {
    /* 00 */ Condition mConditions[2];
};

struct MapEnvEntry {
    /* 00 */ s32 mMapId;
    /* 04 */ u16 mX;
    /* 06 */ u16 mZ;
    /* 08 */ s32 mFgmId;
    /* 0c */ u16 mNearExtent;
    /* 0e */ u16 mFarExtent;
    /* 10 */ u16 mNearVolume;
    /* 12 */ u16 mFarVolume;
    /* 14 */ MapFgmConditions mConditions;
};
