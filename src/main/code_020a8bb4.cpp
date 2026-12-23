#include "main/code_020a8bb4.h"
#include "main/code_020a6d18.h"
#include "main/code_02006e80.h"
#include "main/code_02001650.h"
#include "main/code_02047210.h"
#include "main/code_020148d4.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_02007818.h"
#include "main/code_02048acc.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_0204307c.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b132c.h"
#include "main/code_020a7f7c.h"
#include "code_020c7d94.h"
#include "file_archive_access_7.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"
#include "main/code_020a604c.h"
#include "main/code_020b44a0.h"

#pragma thumb on

inline DemoArrow::DemoArrow() : EffectBase("demo/arrow.dat") {
    Vec3 position;
    mStandDesc = FindEffectBaseEntry(this, "standObjDesc");
    SetBillboardDataAndRestart(this, mStandDesc);
    SetVec(&position, 0, 0, 0x800);
    SetBillboardPosition(this, &position);
    SetEffectBasePolygonId(this, 21);
}

inline DemoArrow::~DemoArrow() {}

void InitTrialFields(Trial *trial) {
    Vec3 scale;
    s32 i;
    trial->mRandom.mValue = (s32) OS_GetTick() | 1;
    trial->mRandom.mSeed = trial->mRandom.mValue;
    trial->mPlayerIndex = 0;
    trial->mTrialId = 0;
    trial->mMap = NULL;
    trial->mHasMap = FALSE;
    trial->mKeepsBestResults = FALSE;
    trial->mUnk_2f5 = 0;
    trial->mUnk_2e0 = 0xffff0000;
    trial->mUseDemoPen = FALSE;
    trial->mUsedDemoPen = FALSE;
    trial->mArrow.mDrawFlags |= 1;
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    trial->mArrow.mScale.x = scale.x;
    trial->mArrow.mScale.y = scale.y;
    trial->mArrow.mScale.z = scale.z;
    for (i = 0; i < 16; i++) {
        trial->mConditions[i].mUsed = FALSE;
    }
    ClearRemovedRecords(trial);
    trial->mSpawnCount = 0;
    trial->mUnk_36c = 0;
    trial->mLastPickGroup = NULL;
    trial->mSpawnGroup = NULL;
    trial->mSpawnInterval = 0;
    trial->mUnk_344 = 0;
    trial->mIntervalCut = 0;
    trial->mMinSpawnInterval = 0;
    trial->mUnk_370 = 0;
    trial->mPendingHp = 0;
    trial->mHpTimer = 0;
    trial->mHpEffectOn = FALSE;
    trial->mExtraGroup = NULL;
    trial->mScore = 0;
    trial->mStartHp = -1;
    trial->mStartTime = -1;
    trial->mPlayFrames = 0;
    trial->mUnk_308 = 0;
    trial->mUnk_2f6 = 0;
    trial->mEnding = FALSE;
    trial->mEndDone = FALSE;
    trial->mMapActionRunning = FALSE;
    trial->mStarted = FALSE;
    trial->mSpawnLimit = 5;
    trial->mQuitState = QUIT_STATE_NONE;
    trial->mNextTrialId = 0;
}

enum Unk020a8f84A { Unk020a8f84A_0 };
enum Unk020a8f84C { Unk020a8f84C_0 };
enum Unk020a8f84D { Unk020a8f84D_0 };
enum Unk020a8f84E { Unk020a8f84E_0 };

Trial::Trial(TrialParams *params) : mRandom(7), mArrow(), mSound() {
    TrialCharacter *character = mCharacters;
    do {
        character->mRef.mCharacter = NULL;
        character++;
    } while (character != &mCharacters[8]);
    InitTrialFields(this);
    mTrialId = params->mTrialId;
    mPlayerIndex = params->mPlayerIndex;
    mUnk_2e6 = params->mUnk_08;
    mUseEndEffect = params->mUseEndEffect;
    if (params->mCarriesProgress != 0) {
        mScore = params->mCarriedProgress.mScore;
        mStartTime = params->mCarriedProgress.mStartTime;
        mStartHp = params->mCarriedProgress.mStartHp;
        mPlayFrames = params->mCarriedProgress.mPlayFrames;
        mUnk_308 = params->mCarriedProgress.mUnk_10;
    }
    Unk020a8f84A commandsIndex = (Unk020a8f84A) params->mTrialId;
    mCommands = gTrialData->mTable[(s32) commandsIndex].mCommands;
    Unk020a8f84C bestResultsIndex = (Unk020a8f84C) params->mTrialId;
    mKeepsBestResults = gTrialData->mTable[(s32) bestResultsIndex].mKeepsBestResults != 0 ? 1 : 0;
    Unk020a8f84D statsIndex = (Unk020a8f84D) params->mTrialId;
    mKeepsStats = gTrialData->mTable[(s32) statsIndex].mKeepsStats != 0 ? 1 : 0;
    mSavedMapSeed = gMapMgr->mRandom.mValue;
    Unk020a8f84E i3 = (Unk020a8f84E) params->mTrialId;
    if (gTrialData->mTable[(s32) i3].mUseFixedSeed != 0) {
        MapMgr *g = gMapMgr;
        RandomState *t = &g->mRandom;
        t->mValue = 15;
        t->mSeed = t->mValue;
    }
    ResetTrial(this);
}

Trial::~Trial() {
    MapMgr *g = gMapMgr;
    RandomState *t;
    Unk02048accH *a;
    t = &g->mRandom;
    a = (Unk02048accH *) t;
    t->mValue = mSavedMapSeed;
    a->mSeed = t->mValue;
    if (mMap != NULL) {
        ReleaseLoadedMap(gMapMgr, (Map *) mMap);
    }
    ResetTrial(this);
    gModeMgr->vfunc_92(0, 0);
    if (mUseDemoPen != 0) {
        SetDemoPenEnabled(gInputMgr, FALSE);
    }
}

// Put every pinned character back at its stored x and z.
void UpdatePinnedCharacters(Trial *trial) {
    s32 i;
    for (i = 0; i < trial->mCharacterCount; i++) {
        Unk02003260A *character =
            IsCharacterHandleValid(&trial->mCharacters[i]) != 0 ? trial->mCharacters[i].mRef.mCharacter : NULL;
        if (character != NULL && trial->mCharacters[i].mPinned != 0) {
            Vec3 position = *character->vfunc_130();
            position.x = trial->mCharacters[i].mPinX;
            position.z = trial->mCharacters[i].mPinZ;
            character->vfunc_128(&position);
        }
    }
}

void PinCharacter(Trial *trial, UnkStruct_0204774c *map, s32 slot) {
    TrialCharacter *entry = &trial->mCharacters[slot - 1];
    Unk02003260A *character = IsCharacterHandleValid(entry) != 0 ? entry->mRef.mCharacter : NULL;
    if (character != NULL) {
        SetWaitControl(gCharacterMgr, character);
        trial->mCharacters[slot - 1].mPinned = TRUE;
        trial->mCharacters[slot - 1].mPinX = character->vfunc_130()->x;
        trial->mCharacters[slot - 1].mPinZ = character->vfunc_130()->z;
    }
}

void MoveTrialCharacterToPoint(Trial *trial, UnkStruct_0204774c *map, s32 slot, s32 offsetX, s32 offsetY,
                               s32 commandArg3) {
    TrialCharacter *entry = &trial->mCharacters[slot - 1];
    Unk02003260A *character = IsCharacterHandleValid(entry) != 0 ? entry->mRef.mCharacter : NULL;
    if (character != NULL) {
        Vec3 position;
        Vec3 origin = map->mUnk_19ec;
        position.x = origin.x;
        position.y = origin.y;
        position.z = origin.z;
        position.x += (offsetX + 128) << 9;
        position.z += (96 - offsetY) << 9;
        RemoveActionControl(gCharacterMgr, character);
        character->vfunc_e4(&position, commandArg3);
        trial->mCharacters[slot - 1].mPinned = FALSE;
    }
}

void UnpinCharacter(Trial *trial, UnkStruct_0204774c *map, s32 slot) {
    TrialCharacter *entry = &trial->mCharacters[slot - 1];
    Unk02003260A *character = IsCharacterHandleValid(entry) != 0 ? entry->mRef.mCharacter : NULL;
    if (character != NULL) {
        RemoveActionControl(gCharacterMgr, character);
        character->vfunc_ec();
        trial->mCharacters[slot - 1].mPinned = FALSE;
    }
}

void StartCharacterLeaving(Trial *trial, UnkStruct_0204774c *map, s32 slot, s32 stateValue) {
    TrialCharacter *entry = &trial->mCharacters[slot - 1];
    Unk02003260A *character = IsCharacterHandleValid(entry) != 0 ? entry->mRef.mCharacter : NULL;
    if (character != NULL) {
        RemoveActionControl(gCharacterMgr, character);
        ((Pokemon *) character)->SetState110WithValue(stateValue);
        trial->mCharacters[slot - 1].mLeaving = TRUE;
        trial->mCharacters[slot - 1].mPinned = FALSE;
    }
}

BOOL IsNoCharacterLeaving(Trial *trial, UnkStruct_0204774c *map) {
    s32 i;
    for (i = 0; i < trial->mCharacterCount; i++) {
        if (IsCharacterHandleValid(&trial->mCharacters[i]) != 0 && trial->mCharacters[i].mLeaving != 0) {
            return FALSE;
        }
    }
    return TRUE;
}

// Delete the characters that have finished leaving.
void RemoveDepartedCharacters(Trial *trial) {
    s32 i;
    for (i = 0; i < trial->mCharacterCount; i++) {
        TrialCharacter *entry = &trial->mCharacters[i];
        Unk02003260A *character = IsCharacterHandleValid(entry) != 0 ? trial->mCharacters[i].mRef.mCharacter : NULL;
        if (character != NULL && trial->mCharacters[i].mLeaving != 0 &&
            ((Pokemon *) character)->IsNotInState110() != 0) {
            trial->mCharacters[i].mLeaving = FALSE;
            if (character != NULL) {
                character->vfunc_04();
            }
            SetCharacterHandle(&entry->mRef, NULL);
        }
    }
}

u32 GetSpeciesOrPartnerSpecies(Trial *trial, s32 speciesId) {
    if (speciesId == PARTNER_SPECIES_ID) {
        return GetPartnerSpecies(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[trial->mPlayerIndex]);
    }
    return speciesId;
}
