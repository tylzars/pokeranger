#pragma once

#include "types.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_02003260G.h"

class UnkStruct_020f18c8;
class CaptureRequest;

extern "C" char SDK_OVERLAY_OV000_ID[];
extern "C" char SDK_OVERLAY_OV001_ID[];
extern "C" char SDK_OVERLAY_OV002_ID[];
extern "C" char SDK_OVERLAY_OV005_ID[];
extern "C" char SDK_OVERLAY_OV006_ID[];
extern "C" char SDK_OVERLAY_OV007_ID[];
extern "C" char SDK_OVERLAY_OV008_ID[];
extern "C" char SDK_OVERLAY_OV009_ID[];
extern "C" char SDK_OVERLAY_OV010_ID[];
extern "C" char SDK_OVERLAY_OV011_ID[];
extern "C" char SDK_OVERLAY_OV012_ID[];
extern "C" char SDK_OVERLAY_OV013_ID[];
extern "C" char SDK_OVERLAY_OV014_ID[];
extern "C" char SDK_OVERLAY_OV015_ID[];

void RequestFirstFactory(UnkStruct_020f18c8 *modeMgr, FactoryBase *factory);
void RequestNextFactory(UnkStruct_020f18c8 *modeMgr, FactoryBase *factory);
void CreateModeFactories(UnkStruct_020f18c8 *modeMgr);
CaptureRequest *ConstructCaptureRequest(CaptureRequest *request);

struct CaptureRequestEntry {
    /* 00 */ s32 mSpecies;
    /* 04 */ s32 mHeading;
    /* 08 */ u8 mNotRemovable;
    /* 09 */ u8 mHasCharacter;
    /* 0c */ CharacterHandle mHandle;
};

struct CapturePokemonArray {
    /* 00 */ CaptureRequestEntry mEntries[8];
};

class CaptureRequest {
public:
    CaptureRequest();
    CaptureRequest(const CaptureRequest &a);

    /* 00 */ s16 mPartyIndex;
    /* 02 */ s16 mCaptureMapId;
    /* 04 */ s16 mTimeLimit;
    /* 06 */ s16 mPokemonCount;
    /* 08 */ Vec3 mPosX;
    /* 14 */ s32 mEncountTextId;
    /* 18 */ s32 mEncountPokemonId;
    /* 1c */ s32 mClearMessageId;
    /* 20 */ s32 mCaptureSeqId;
    /* 24 */ u16 mEncountKind;
    /* 26 */ u8 mIcon18Forbidden;
    /* 27 */ u8 mNoPartners;
    /* 28 */ u8 mSkipsJoinParty;
    /* 29 */ u8 mExperienceDisabled;
    /* 2a */ u8 mUsesRevive;
    /* 2b */ u8 mForcedCapture;
    /* 2c */ u8 mDeletesCaptured;
    /* 2d */ u8 mRecordsNewPokemon;
    /* 2e */ u8 mShowsNewPokemon;
    /* 2f */ u8 mUnk_2f;
    /* 30 */ CapturePokemonArray mPokemon;
};

inline CaptureRequest::CaptureRequest() {
    ConstructCaptureRequest(this);
}
