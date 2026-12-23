#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"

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
    CaptureRequest(const CaptureRequest &source);

    /* 00 */ s16 mPartyIndex;
    /* 02 */ s16 mCaptureMapId;
    /* 04 */ s16 mTimeLimit;
    /* 06 */ s16 mPokemonCount;
    /* 08 */ Vec3 mPosition;
    /* 14 */ s32 mEncountTextId;
    /* 18 */ s32 mEncountSpeciesNo;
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
