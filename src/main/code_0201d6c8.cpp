#include "main/code_0201dba4.h"
#include "ov000/code_020fa3a0.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "ov005/code_020fa3a0_ov005.h"
#include "ov007/code_020fa3a0_ov007.h"
#include "ov012/code_020fa3a0_ov012.h"
#include "ov014/code_020fa3a0_ov014.h"
#include "ov001/code_020fa3a0_ov001.h"
#include "ov008/code_020fa3a0_ov008.h"
#include "ov011/code_020fa3a0_ov011.h"
#include "ov006/code_020fa3a0_ov006.h"
#include "ov009/code_020fa3a0_ov009.h"
#include "ov010/code_020fa3a0_ov010.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_0201f150.h"
#include "main/code_020b6508.h"
#include "main/code_020621d8.h"
#include "registers.h"
#include "main/code_02096248.h"
#include "main/code_0201f8d4.h"
#include "code_020c22f0.h"
#include "main/code_0201f034.h"
#include "cpu_copy_fill.h"
#include "main/code_020af688.h"
#include "main/code_020a8bb4.h"
#include "main/code_0202aab8.h"
#include "code_020cc1b8.h"
#include "code_020c1f28.h"
#include "code_020bc990.h"
#include "main/code_02003260.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201b174.h"
#include "main/code_0201b854.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_0201d38c.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a7828.h"
#include "main/code_0201a654.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0206fd84.h"
#include "main/code_020a6d18.h"
#include "main/code_020b0820.h"
#include "main/code_02001184.h"
#include "main/code_02007bc4.h"
#include "main/code_0209b2f0.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201cff4.h"
#include "main/code_0201d4e4.h"
#include "main/code_02065d68.h"
#include "main/code_020a5584.h"
#include "main/code_020a5c54.h"
#include "main/code_020b7ce0.h"
#include "main/code_020b494c.h"
#include "main/code_020346f0.h"
#include "main/code_020296f4.h"
#include "main/code_02000b88_a.h"
#include "main/code_020e89dc.h"

#pragma thumb off

template <class F, class M> Mode *Factory<F, M>::CreateMode() {
    return new M();
}

#pragma thumb on

FactoryModeTravel *gFactoryModeTravel;
FactoryModeCopyright *gFactoryModeCopyright;
FactoryModeField *gFactoryModeField;
FactoryModeCommu *gFactoryModeCommu;
FactoryModeDistselect *gFactoryModeDistselect;
FactoryModeWarning *gFactoryModeWarning;
FactoryModeLetter *gFactoryModeLetter;
FactoryModeTitle *gFactoryModeTitle;
FactoryModeNameselect *gFactoryModeNameselect;
FactoryModeCheckSystem *gFactoryModeCheckSystem;
FactoryModeSaveComplete *gFactoryModeSaveComplete;
FactoryModeStaffroll *gFactoryModeStaffroll;
FactoryModeDictionary *gFactoryModeDictionary;
UnkStruct_020f18c8 *gModeMgr;

CaptureRequest *ConstructCaptureRequest(CaptureRequest *request) {
    CaptureRequestEntry *entry = request->mPokemon.mEntries;
    CaptureRequestEntry *unusedEnd = &request->mPokemon.mEntries[8];
    do {
        entry->mHandle.mCharacter = 0;
        entry++;
    } while (entry != &request->mPokemon.mEntries[8]);
    return request;
}

enum Unk0201f3d0C { Unk0201f3d0C_0 };
enum Unk0201f3d0D { Unk0201f3d0D_0 };

CaptureRequest::CaptureRequest(const CaptureRequest &a) {
    s32 i;
    CaptureRequestEntry *p = mPokemon.mEntries;
    do {
        p->mHandle.mCharacter = 0;
        p++;
    } while (p != &mPokemon.mEntries[8]);
    mPartyIndex = a.mPartyIndex;
    mCaptureMapId = a.mCaptureMapId;
    mTimeLimit = a.mTimeLimit;
    mPokemonCount = a.mPokemonCount;
    mPosX.x = a.mPosX.x;
    mPosX.y = a.mPosX.y;
    mPosX.z = a.mPosX.z;
    mEncountTextId = a.mEncountTextId;
    mEncountPokemonId = a.mEncountPokemonId;
    mClearMessageId = a.mClearMessageId;
    mCaptureSeqId = a.mCaptureSeqId;
    mEncountKind = a.mEncountKind;
    mIcon18Forbidden = a.mIcon18Forbidden;
    mNoPartners = a.mNoPartners;
    mSkipsJoinParty = a.mSkipsJoinParty;
    mExperienceDisabled = a.mExperienceDisabled;
    mUsesRevive = a.mUsesRevive;
    mForcedCapture = a.mForcedCapture;
    mDeletesCaptured = a.mDeletesCaptured;
    mRecordsNewPokemon = a.mRecordsNewPokemon;
    mShowsNewPokemon = a.mShowsNewPokemon;
    mUnk_2f = a.mUnk_2f;
    for (i = 0; i < 8; i++) {
        mPokemon.mEntries[i].mSpecies = a.mPokemon.mEntries[i].mSpecies;
        mPokemon.mEntries[i].mHeading = a.mPokemon.mEntries[i].mHeading;
        mPokemon.mEntries[i].mNotRemovable = a.mPokemon.mEntries[i].mNotRemovable;
        mPokemon.mEntries[i].mHasCharacter = a.mPokemon.mEntries[i].mHasCharacter;
        Unk0201f3d0C t = (Unk0201f3d0C) a.mPokemon.mEntries[i].mHandle.mCharacter;
        Unk0201f3d0D u = (Unk0201f3d0D) a.mPokemon.mEntries[i].mHandle.mSerial;
        mPokemon.mEntries[i].mHandle.mCharacter = (Character *) t;
        mPokemon.mEntries[i].mHandle.mSerial = u;
    }
}

inline ModeBase::ModeBase() {
    mSoundSeqId = -0x10000;
}

Mode::Mode() {}

Mode::~Mode() {}

inline FactoryModeTitle::FactoryModeTitle() : Factory<FactoryModeTitle, ModeTitle>(&gFactoryModeTitle) {}

inline FactoryModeField::FactoryModeField() : Factory<FactoryModeField, ModeField>(&gFactoryModeField) {}

inline FactoryModeNameselect::FactoryModeNameselect()
    : Factory<FactoryModeNameselect, ModeNameselect>(&gFactoryModeNameselect) {}

inline FactoryModeDistselect::FactoryModeDistselect()
    : Factory<FactoryModeDistselect, ModeDistselect>(&gFactoryModeDistselect) {}

inline FactoryModeLetter::FactoryModeLetter() : Factory<FactoryModeLetter, ModeLetter>(&gFactoryModeLetter) {}

inline FactoryModeWarning::FactoryModeWarning() : Factory<FactoryModeWarning, ModeWarning>(&gFactoryModeWarning) {}

inline FactoryModeCopyright::FactoryModeCopyright()
    : Factory<FactoryModeCopyright, ModeCopyright>(&gFactoryModeCopyright) {}

inline FactoryModeTravel::FactoryModeTravel() : Factory<FactoryModeTravel, ModeTravel>(&gFactoryModeTravel) {}

inline FactoryModeStaffroll::FactoryModeStaffroll()
    : Factory<FactoryModeStaffroll, ModeStaffroll>(&gFactoryModeStaffroll) {}

inline FactoryModeSaveComplete::FactoryModeSaveComplete()
    : Factory<FactoryModeSaveComplete, ModeSaveComplete>(&gFactoryModeSaveComplete) {}

inline FactoryModeCheckSystem::FactoryModeCheckSystem()
    : Factory<FactoryModeCheckSystem, ModeCheckSystem>(&gFactoryModeCheckSystem) {}

inline FactoryModeCommu::FactoryModeCommu() : Factory<FactoryModeCommu, ModeCommu>(&gFactoryModeCommu) {}

inline FactoryModeDictionary::FactoryModeDictionary()
    : Factory<FactoryModeDictionary, ModeDictionary>(&gFactoryModeDictionary) {}

void CreateModeFactories(UnkStruct_020f18c8 *modeMgr) {
    new FactoryModeTitle;
    new FactoryModeField;
    new FactoryModeNameselect;
    new FactoryModeDistselect;
    new FactoryModeLetter;
    new FactoryModeWarning;
    new FactoryModeCopyright;
    new FactoryModeTravel;
    new FactoryModeStaffroll;
    new FactoryModeSaveComplete;
    new FactoryModeCheckSystem;
    new FactoryModeCommu;
    new FactoryModeDictionary;
    RequestFirstFactory(modeMgr, gFactoryModeCheckSystem);
}

void RequestNextFactory(UnkStruct_020f18c8 *modeMgr, FactoryBase *factory) {
    modeMgr->mNextFactory = factory;
}

void RequestFirstFactory(UnkStruct_020f18c8 *modeMgr, FactoryBase *factory) {
    RequestNextFactory(modeMgr, factory);
}

ModeBank::ModeBank() {
    mBgBank = 0;
    mObjBank = 0;
    mBgExtPlttBank = 0;
    mUnk_0c = 0;
    mTexBank = 0;
    mTexPlttBank = 0;
    mUnk_18 = 0;
    mSubBgBank = 0;
    mSubObjBank = 0;
    mSubBgExtPlttBank = 0;
    mUnk_28 = 0;
}

void SetBgBank(ModeBank &bank, s32 value) {
    QueueCallOneArg(gCallQueue, 1, value);
    bank.mBgBank = value;
}

void SetObjBank(ModeBank &bank, s32 value) {
    QueueCallOneArg(gCallQueue, 2, value);
    bank.mObjBank = value;
}

void SetBgExtPlttBank(ModeBank &bank, s32 value) {
    QueueCallOneArg(gCallQueue, 3, value);
    bank.mBgExtPlttBank = value;
}

void SetTexBank(ModeBank &bank, s32 value) {
    QueueCallOneArg(gCallQueue, 5, value);
    bank.mTexBank = value;
}

void SetTexPlttBank(ModeBank &bank, s32 value) {
    QueueCallOneArg(gCallQueue, 6, value);
    bank.mTexPlttBank = value;
}

void SetSubBgBank(ModeBank &bank, s32 value) {
    QueueCallOneArg(gCallQueue, 8, value);
    bank.mSubBgBank = value;
}

void SetSubObjBank(ModeBank &bank, s32 value) {
    QueueCallOneArg(gCallQueue, 9, value);
    bank.mSubObjBank = value;
}

void SetSubBgExtPlttBank(ModeBank &bank, s32 value) {
    QueueCallOneArg(gCallQueue, 10, value);
    bank.mSubBgExtPlttBank = value;
}

#pragma thumb off

void ClearMemoryFast(void *dest, u32 size) {
    vu32 zero = 0;
    MIi_CpuClearFast(zero, dest, size);
}

void FillMemoryFast(void *dest, u32 value, u32 size) {
    vu32 fill = value;
    MIi_CpuClearFast(fill, dest, size);
}

#pragma thumb on

enum Unk0201ef40A { Unk0201ef40A_0 };
enum Unk0201ef40B { Unk0201ef40B_0 };
enum Unk0201ef40C { Unk0201ef40C_0 };
enum Unk0201ef40D { Unk0201ef40D_0 };
// Queues the calls that clear video memory, both OAMs and both palettes.
void QueueClearVideoMemory(ModeBank &bank) {
    QueueCallOneArg(gCallQueue, 13, 0x1ff);
    Unk0201ef40A clearFunc = (Unk0201ef40A) (s32) ClearMemoryFast;
    QueueCallThreeArgs(gCallQueue, 149, clearFunc, 0x6800000, 0xa4000);
    QueueCall(gCallQueue, 38);
    Unk0201ef40D regionSize = (Unk0201ef40D) 0x400;
    Unk0201ef40C oamValue = (Unk0201ef40C) 0xc0;
    Unk0201ef40B fillFunc = (Unk0201ef40B) (s32) FillMemoryFast;
    QueueCallFourArgs(gCallQueue, 150, fillFunc, 0x7000000, oamValue, regionSize);
    QueueCallThreeArgs(gCallQueue, 149, clearFunc, 0x5000000, regionSize);
    QueueCallFourArgs(gCallQueue, 150, fillFunc, 0x7000400, oamValue, regionSize);
    QueueCallThreeArgs(gCallQueue, 149, clearFunc, 0x5000400, regionSize);
}

// Queues the calls that release the video memory banks from their uses.
void QueueDisableVramBanks(ModeBank *bank) {
    QueueCall(gCallQueue, 26);
    QueueCall(gCallQueue, 27);
    QueueCall(gCallQueue, 28);
    QueueCall(gCallQueue, 29);
    QueueCall(gCallQueue, 30);
    QueueCall(gCallQueue, 31);
    QueueCall(gCallQueue, 32);
    QueueCall(gCallQueue, 33);
    QueueCall(gCallQueue, 34);
    QueueCall(gCallQueue, 35);
    QueueCall(gCallQueue, 36);
}

inline ModeSoundLoad::~ModeSoundLoad() {}

ModeMgr::ModeMgr() : mCurrentMode(NULL), mCurrentFactory(NULL), mNextFactory(NULL) {
    InitWazaSound(&mWazaSound);
    gPlayStats = &mPlayStats;
    LoadPokemonDataTable(&mPokemonDataTable);
    LoadYakumonoCsv(&mYakumonoCsv);
    InitItemTable(&mItemTable);
    LoadTrialData(&mTrialData);
    InitLineScroll(&mLineScrollMgr);
    InitMicrophoneHistory(&mMicrophoneHistory);
    mGameData.Init();
    InitMissionData(&mMissionData);
    mResetEnabled = 1;
    mSleepEnabled = 1;
    mPauseTimer = 0;
    mPauseDelayTimer = 0;
    mPendingPauseFrameCount = 0;
    gModeMgr = (UnkStruct_020f18c8 *) this;
    QueueCall(gCallQueue, 42);
    QueueCall(gCallQueue, 46);
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, 16);
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, 16);
    StartMainScreenFadeToWhite(this, 0);
    StartSubScreenFadeToWhite(this, 0);
}

ModeMgr::~ModeMgr() {
    if (mCurrentMode != NULL) {
        delete mCurrentMode;
    }
    gModeMgr = NULL;
    ReleaseMissionData(&mMissionData);
    mGameData.Release();
    ReleaseMicrophoneHistory(&mMicrophoneHistory);
    gLineScrollMgr = NULL;
    ReleaseTrialData(&mTrialData);
    ReleaseItemTable(&mItemTable);
    ReleaseYakumonoCsv(&mYakumonoCsv);
    ReleasePokemonDataTable(&mPokemonDataTable);
    gPlayStats = NULL;
    ReleaseWazaSound(&mWazaSound);
}

// One frame: switches modes if requested, then updates the mode and the objects.
void ModeMgr::Update() {
    FactoryBase *factory = mNextFactory;
    if (factory != NULL) {
        mNextFactory = NULL;
        if (mCurrentMode != NULL) {
            ModeBank bank = *mCurrentMode;
            delete mCurrentMode;
            QueueDisableVramBanks(&bank);
            if (mNextFactory != NULL) {
                factory = mNextFactory;
                mNextFactory = NULL;
            }
        }
        if (mCurrentFactory != NULL) {
            DC_FlushAll();
            IC_InvalidateAll();
            FS_UnloadOverlay(0, mCurrentFactory->GetOverlayId());
        }
        FS_LoadOverlay(0, factory->GetOverlayId());
        DC_FlushAll();
        IC_InvalidateAll();
        mCurrentFactory = factory;
        mCurrentMode = factory->CreateMode();
    }
    if (mCurrentMode != NULL) {
        FactoryBase *nextFactory = mCurrentMode->UpdateMode();
        if (mNextFactory == NULL) {
            mNextFactory = nextFactory;
        }
    }
    if (mPauseTimer != 0) {
        mPauseTimer--;
    }
    if (mPauseDelayTimer != 0) {
        mPauseDelayTimer--;
        if (mPauseDelayTimer == 0) {
            mPauseTimer = mPendingPauseFrameCount;
            mPendingPauseFrameCount = 0;
        }
    }
    UpdateAllObjs(&mObjMgrs.mObjMainMgr);
    UpdateAllObjs(&mObjMgrs.mObjSubMgr);
    AnimateAllObjs(&mObjMgrs.mObjMainMgr);
    AnimateAllObjs(&mObjMgrs.mObjSubMgr);
    DrawAllObjs(&mObjMgrs.mObjMainMgr);
    DrawAllObjs(&mObjMgrs.mObjSubMgr);
    UpdateScreenFadesAndVolume(this);
    UpdateMicrophoneHistory(&mMicrophoneHistory);
    UpdateLineScrolls(&mLineScrollMgr);
}

s32 ModeMgr::SetPlayerDragVisible(s32 player, u8 visible) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetPlayerDragVisible(gGameData->mPlayerInputIndices[player], visible);
        return visible;
    }
    return 0;
}

s32 ModeMgr::SetPlayerPriorityLimitRaised(s32 player, s32 raised) {
    if (mCurrentMode != NULL) {
        s32 inputIndex = gGameData->mPlayerInputIndices[player];
        if (raised != 0) {
            mCurrentMode->SetPlayerPriorityLimit(inputIndex, 7);
        } else {
            mCurrentMode->SetPlayerPriorityLimit(inputIndex, 3);
        }
        return raised;
    }
    return 0;
}

s32 ModeMgr::SetAllPriorityLimitsRaised(s32 raised) {
    s32 count = gGameData->mPlayerCount;
    s32 player = 0;
    for (; player < count; player++) {
        SetPlayerPriorityLimitRaised(player, raised);
    }
    return raised;
}

s32 ModeMgr::SetMenuPriorityLimitRaised(s32 player, s32 raised) {
    if (mCurrentMode != NULL) {
        s32 inputIndex = gGameData->mPlayerInputIndices[player];
        if (raised != 0) {
            mCurrentMode->SetPlayerPriorityLimit(inputIndex, 7);
        } else {
            mCurrentMode->SetPlayerPriorityLimit(inputIndex, 3);
        }
        return raised;
    }
    return 0;
}

BOOL ModeSoundLoad::IsSoundGroupLoadedBelowKind3(s32 groupNo) {
    s32 index = 0;
    s32 count = mGroupCount;
    for (; index < count; index++) {
        if (mGroups[index].mKind != 3 && groupNo == mGroups[index].mGroupNo) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL ModeSoundLoad::IsSoundGroupLoadedAsKind(s32 kind, s32 groupNo) {
    s32 index = 0;
    s32 count = mGroupCount;
    for (; index < count; index++) {
        if (kind == mGroups[index].mKind && groupNo == mGroups[index].mGroupNo) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL ModeSoundLoad::IsSoundGroupLoaded(s32 groupNo) {
    s32 index = 0;
    s32 count = mGroupCount;
    for (; index < count; index++) {
        if (groupNo == mGroups[index].mGroupNo) {
            return TRUE;
        }
    }
    return FALSE;
}

void ModeSoundLoad::ResetSoundGroups() {
    s32 kind;
    StopAllSoundSeqs(gSound, 0);
    ReloadSoundArchive(gSound);
    mPendingHeapState = -1;
    mGroupCount = 0;
    for (kind = 0; kind < 4; kind++) {
        mKindHeapStates[kind] = -1;
    }
}

enum Unk0201e6fcA { Unk0201e6fcA_0 };

void ModeSoundLoad::UnloadSoundGroupsFromKind(s32 kind) {
    s32 heapState = mKindHeapStates[kind];
    if (heapState != -1) {
        s32 index;
        s32 count;
        mPendingHeapState = heapState;
        LoadSoundHeapState(gSound, mPendingHeapState);
        for (index = 0, count = mGroupCount; index < count; index++) {
            if (kind == mGroups[index].mKind) {
                mGroupCount = index;
                break;
            }
        }
        Unk0201e6fcA none = (Unk0201e6fcA) -1;
        for (; kind < 4; kind++) {
            mKindHeapStates[kind] = none;
        }
    }
}

void ModeSoundLoad::UnloadSoundGroupsFromKind1() {
    UnloadSoundGroupsFromKind(1);
}

void ModeSoundLoad::UnloadSoundGroupsFromKind2() {
    UnloadSoundGroupsFromKind(2);
}

// Resets the sound heap and loads the groups again up to the first one of the kind.
void ModeSoundLoad::ReloadSoundGroupsBeforeKind(s32 kind) {
    LoadedSoundGroup groups[8];
    s32 index;
    s32 count = mGroupCount;
    for (index = 0; index < count; index++) {
        groups[index] = mGroups[index];
    }
    ResetSoundGroups();
    for (index = 0; index < count; index++) {
        if (kind == groups[index].mKind) {
            return;
        }
        switch (groups[index].mKind) {
            case 0:
                LoadKind0SoundGroup(groups[index].mGroupNo);
                break;
            case 1:
                LoadKind1SoundGroup(groups[index].mGroupNo);
                break;
            case 2:
                LoadKind2SoundGroup(groups[index].mGroupNo);
                break;
            case 3:
                LoadKind3SoundGroup(groups[index].mGroupNo);
                break;
        }
    }
}

// Loads a sound group unless loaded, keeping the heap state from before each kind.
BOOL ModeSoundLoad::AddSoundGroup(s32 kind, s32 groupNo) {
    s32 heapState;
    s32 index;
    if (mGroupCount < 8) {
        if (IsSoundGroupLoaded(groupNo) != 0) {
            return TRUE;
        }
        if (mKindHeapStates[kind] == -1) {
            heapState = mPendingHeapState;
            if (heapState == -1) {
                heapState = SaveSoundHeapState(gSound);
            }
            for (index = 0; index <= kind; index++) {
                if (mKindHeapStates[index] == -1) {
                    mKindHeapStates[index] = heapState;
                }
            }
        }
        LoadSoundGroup(gSound, groupNo);
        mGroups[mGroupCount].mKind = kind;
        mGroups[mGroupCount].mGroupNo = groupNo;
        mGroupCount++;
        mPendingHeapState = -1;
    } else {
        return FALSE;
    }
}

BOOL ModeSoundLoad::SetSoundGroup(s32 kind, s32 groupNo) {
    if (IsSoundGroupLoadedAsKind(kind, groupNo) == 0 && mKindHeapStates[kind] != -1) {
        UnloadSoundGroupsFromKind(kind);
    }
    return AddSoundGroup(kind, groupNo);
}

void ModeSoundLoad::LoadKind0SoundGroup(s32 groupNo) {
    AddSoundGroup(0, groupNo);
}

void ModeSoundLoad::LoadKind1SoundGroup(s32 groupNo) {
    AddSoundGroup(1, groupNo);
}

void ModeSoundLoad::LoadKind2SoundGroup(s32 groupNo) {
    SetSoundGroup(2, groupNo);
}

void ModeSoundLoad::LoadKind3SoundGroup(s32 groupNo) {
    if (SetSoundGroup(3, groupNo) == 0) {
        ReloadSoundGroupsBeforeKind(3);
        SetSoundGroup(3, groupNo);
    }
}

// Starts a sequence with its group; if that fails, rebuilds the groups and tries again.
void ModeSoundLoad::StartSoundSeqWithGroup(s32 groupNo, s32 seqNo, s32 fadeFrames) {
    LoadKind3SoundGroup(groupNo);
    seqNo &= 0xffff0fff;
    if (StartSoundSeq(gSound, seqNo, fadeFrames) == 0) {
        gModeMgr->mSoundLoad.ResetSoundGroups();
        gModeMgr->mSoundLoad.LoadKind0SoundGroup(3);
        gModeMgr->mSoundLoad.LoadKind0SoundGroup(2);
        gModeMgr->mSoundLoad.LoadKind1SoundGroup(6);
        LoadKind3SoundGroup(groupNo);
        StartSoundSeq(gSound, seqNo, fadeFrames);
    }
}

s32 ModeSoundLoad::StopModeSoundSeq(s32 fadeFrames) {
    return StopSoundSeq(gSound, fadeFrames);
}

s32 ModeSoundLoad::IsModeSoundSeqPlaying() {
    return IsSoundSeqPlaying(gSound);
}

void ModeBase::SetOverrideSoundSeq(s32 groupNo, s32 seqNo) {
    mSoundSeqId = groupNo;
    gModeMgr->mSoundLoad.StartSoundSeqWithGroup(groupNo, seqNo, 0);
}

void ModeBase::SetBaseSoundSeq(s32 groupNo, s32 seqNo) {
    mSoundSeqId = groupNo;
    gModeMgr->mSoundLoad.StartSoundSeqWithGroup(groupNo, seqNo, 0);
}

void ModeBase::StartSoundSeqById(s32 seqId, s32 fadeFrames) {
    mSoundSeqId = seqId;
    gModeMgr->mSoundLoad.StartSoundSeqWithGroup((u32) seqId >> 16, seqId & 0xffff, fadeFrames);
}

void ModeBase::StopCurrentSoundSeq(s32 fadeFrames) {
    mSoundSeqId = -0x10000;
    gModeMgr->mSoundLoad.StopModeSoundSeq(fadeFrames);
}

void ModeBase::RequestMission(s32 missionId, s32 arg) {
    volatile Unk0201e330 request;
    GameData *game;
    PlayerRecord *record;
    s32 player;
    gGameData->SetupNewGame();
    InitParty(gGameData->mParties, 0);
    record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0];
    if (missionId > 0x1000) {
        record->mMissionRecords[missionId - 0x1000].mStatus = 2;
        SetProgressVariable(record);
    }
    for (player = 0; player < gGameData->mPlayerCount; player++) {
        SetupStartMembers((*(GameData **) &gGameData)->mParties + player, 1);
    }
    CompleteEarlierMissions(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], missionId);
    if (missionId >= DELIVERY_MISSION_FIRST_ID && missionId <= DELIVERY_MISSION_LAST_ID) {
        gGameData->SetupForMission(missionId);
    }
    gMissionData->mRequestedId = missionId;
    request.mMapId = 0;
    request.mUnk_0d = 0;
    request.mIsFreeMode = 0;
    game = gGameData;
    game->mNextMissionId = missionId;
    game->mNextMissionInfoIndex = arg;
    game->mNextMapId = request.mMapId;
    game->mNextIsFreeMode = request.mIsFreeMode;
    game->mUnk_7429 = request.mUnk_0d;
}

void SetupGameForMission(void *unused, s32 missionId) {
    gGameData->SetupForMission(missionId);
}

s32 ModeBase::SetPlayerPriorityLimit(s32 player, s32 limit) {
    return 1;
}

s32 ModeMgr::GetReleaseCount(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetReleaseCount(player);
    }
    return 0;
}

s32 ModeMgr::RequestMenu(s32 request, s32 requestArg1, s32 requestArg2, s32 requestArg3) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMenu(request, requestArg1, requestArg2, requestArg3);
    }
    return 0;
}

void ModeMgr::SetRestartScript(s32 player) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetRestartScript(player);
    }
}

BOOL ModeMgr::IsHealDone(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsHealDone(player);
    }
    return FALSE;
}

void ModeMgr::AddHealAmount(s32 player, s32 amount, bool showsEffect) {
    if (mCurrentMode != NULL) {
        mCurrentMode->AddHealAmount(player, amount, showsEffect);
    }
}

u8 ModeMgr::IsMenuSaveEnabled() {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsMenuSaveEnabled();
    }
    return 1;
}

void ModeMgr::SetMenuSaveEnabled(bool value) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetMenuSaveEnabled(value);
    }
}

void ModeMgr::SetHpGaugeShowNowRequested(bool requested) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetHpGaugeShowNowRequested(requested);
    }
}

void ModeMgr::SetMessageCharacter(Character *character) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetMessageCharacter(character);
    }
}

void ModeMgr::SetMessagesDisabled(bool disabled) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetMessagesDisabled(disabled);
    }
}

void ModeMgr::SetTouchDragDisabled(bool disabled) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetTouchDragDisabled(disabled);
    }
}

void ModeMgr::SetMenuOpenMode(s32 openMode) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetMenuOpenMode(openMode);
    }
}

void ModeMgr::RequestStaffroll(s32 player) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestStaffroll(player);
    }
}

s32 ModeMgr::IsSaveDone() {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsSaveDone();
    }
    return 0;
}

s32 ModeMgr::RequestSave(s32 saveKind, s32 saveArgument) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestSave(saveKind, saveArgument);
    }
    return 0;
}

void ModeMgr::ResetCameraToPlayer(s32 player, s32 frames) {
    if (mCurrentMode != NULL) {
        mCurrentMode->ResetCameraToPlayer(player, frames);
    }
}

s32 ModeMgr::IsPointOnCaptureMenu(s32 x, s32 y) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsPointOnCaptureMenu(x, y);
    }
    return 0;
}

s32 ModeMgr::IsScreenTelopDone() {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsScreenTelopDone();
    }
    return 0;
}

void ModeMgr::StartScreenTelop(s32 rowId, s32 variant) {
    if (mCurrentMode != NULL) {
        mCurrentMode->StartScreenTelop(rowId, variant);
    }
}

s32 ModeMgr::IsCaptureTimed(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsCaptureTimed(player);
    }
    return 0;
}

s32 ModeMgr::GetCaptureTime(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetCaptureTime(player);
    }
    return 0;
}

s32 ModeMgr::RequestRemoveMember(s32 player, u32 memberIndex) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestRemoveMember(player, memberIndex);
    }
    return 0;
}

s32 ModeMgr::GetBaseSoundSeqId() {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetBaseSoundSeqId();
    }
    return -0x10000;
}

s32 ModeMgr::GetSoundSeqId() {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetSoundSeqId();
    }
    return -0x10000;
}

void ModeMgr::StopCurrentSoundSeq(s32 fadeFrames) {
    if (mCurrentMode != NULL) {
        mCurrentMode->StopCurrentSoundSeq(fadeFrames);
    }
}

void ModeMgr::StartSoundSeqById(s32 seqId, s32 fadeFrames) {
    if (mCurrentMode != NULL) {
        mCurrentMode->StartSoundSeqById(seqId, fadeFrames);
    }
}

void ModeMgr::SetBaseSoundSeq(s32 seqId, s32 fadeFrames) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetBaseSoundSeq(seqId, fadeFrames);
    }
}

void ModeMgr::SetOverrideSoundSeq(s32 seqId, s32 fadeFrames) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetOverrideSoundSeq(seqId, fadeFrames);
    }
}

void ModeMgr::RequestCaptureEnd(s32 player) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestCaptureEnd(player);
    }
}

void ModeMgr::func_v80(s32 player) {
    if (mCurrentMode != NULL) {
        mCurrentMode->func_v80(player);
    }
}

s32 ModeMgr::func_v79(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->func_v79(player);
    }
    return 0;
}

s32 ModeMgr::func_v78(s32 player, Pokemon *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->func_v78(player, character);
    }
    return 0;
}

s32 ModeMgr::AddUsedPokemon(s32 player, Pokemon *character, s32 entryKind) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->AddUsedPokemon(player, character, entryKind);
    }
    return 0;
}

s32 ModeMgr::PickLineupPokemon(s32 player, Pokemon *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->PickLineupPokemon(player, character);
    }
    return 0;
}

void ModeMgr::SetCaptureBlockScript(s32 player, s32 scriptId) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetCaptureBlockScript(player, scriptId);
    }
}

void ModeMgr::SetMenuCloseScript(s32 player, s32 scriptId) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetMenuCloseScript(player, scriptId);
    }
}

s32 ModeMgr::GetDelayedScript(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetDelayedScript(player);
    }
    return 0;
}

void ModeMgr::SetDelayedScript(s32 player, s32 scriptId, s32 delayFrames) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetDelayedScript(player, scriptId, delayFrames);
    }
}

s32 ModeMgr::GetIdleScript(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetIdleScript(player);
    }
    return 0;
}

void ModeMgr::SetIdleScript(s32 player, s32 scriptId, s32 delayFrames, bool cancelsOnMove) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetIdleScript(player, scriptId, delayFrames, cancelsOnMove);
    }
}

s32 ModeMgr::GetCaptureEndScript(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetCaptureEndScript(player);
    }
    return 0;
}

void ModeMgr::SetCaptureEndScript(s32 player, s32 scriptId, bool keepsScript) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetCaptureEndScript(player, scriptId, keepsScript);
    }
}

void ModeMgr::RequestHelpDone(s32 player) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestHelpDone(player);
    }
}

u8 ModeMgr::IsTrialRequested(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsTrialRequested(player);
    }
    return FALSE;
}

u8 ModeMgr::IsCaptureRequested(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsCaptureRequested(player);
    }
    return FALSE;
}

s32 ModeMgr::IsIdle(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsIdle(player);
    }
    return 0;
}

void ModeMgr::RequestEffects(s32 player, s32 effectCount) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestEffects(player, effectCount);
    }
}

void ModeMgr::RequestItem(s32 player, s32 itemKind) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestItem(player, itemKind);
    }
}

void ModeMgr::RequestMissionClearTelop(s32 player, s32 requested) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestMissionClearTelop(player, requested);
    }
}

s32 ModeMgr::IsTelopDone(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsTelopDone(player);
    }
    return 1;
}

void ModeMgr::RequestTelop(s32 player, s32 telopCode) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestTelop(player, telopCode);
    }
}

Unk020346f0J *ModeMgr::GetCompeResult(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetCompeResult(player);
    }
    return NULL;
}

Unk020346f0F *ModeMgr::GetTrialResult(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetTrialResult(player);
    }
    return NULL;
}

s32 ModeMgr::RequestTrial(TrialParams *params) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestTrial(params);
    }
    return 0;
}

CaptureResults *ModeMgr::GetCaptureResult(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetCaptureResult(player);
    }
    return NULL;
}

s32 ModeMgr::RequestCapture(CaptureRequest *request) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestCapture(request);
    }
    return 0;
}

CaptureRequest ModeMgr::MakeCaptureRequest(const Vec3 *pos, Pokemon *character) {
    return mCurrentMode != NULL ? mCurrentMode->MakeCaptureRequest(pos, character) : MakeCaptureRequest(pos, character);
}

s32 ModeMgr::SetFreezeFlag4(s32 frozen) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetFreezeFlag4(frozen);
    }
    return 0;
}

s32 ModeMgr::SetEnabledFlag4(s32 enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetEnabledFlag4(enabled);
    }
    return 0;
}

s32 ModeMgr::SetEnabledFlag2(s32 enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetEnabledFlag2(enabled);
    }
    return 0;
}

s32 ModeMgr::SetEnabledFlag1(s32 enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetEnabledFlag1(enabled);
    }
    return 0;
}

s32 ModeMgr::SetCaptureMenuLocked(s32 player, s32 locked) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetCaptureMenuLocked(player, locked);
    }
    return 0;
}

s32 ModeMgr::SetMenuItem18Enabled(s32 player, s32 enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetMenuItem18Enabled(player, enabled);
    }
    return 0;
}

s32 ModeMgr::SetMenuItem19Enabled(s32 player, s32 enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetMenuItem19Enabled(player, enabled);
    }
    return 0;
}

s32 ModeMgr::SetupCaptureMenuButtons(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetupCaptureMenuButtons(player);
    }
    return 0;
}

s32 ModeMgr::CloseLocalMenu(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->CloseLocalMenu(player);
    }
    return 0;
}

s32 ModeMgr::OpenPlayerNoteTapMenu(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->OpenPlayerNoteTapMenu(player);
    }
    return 0;
}

s32 ModeMgr::OpenPlayerCaptureMenu(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->OpenPlayerCaptureMenu(player);
    }
    return 0;
}

s32 ModeMgr::ShowCharacterInMenu(s32 player, Pokemon *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->ShowCharacterInMenu(player, character);
    }
    return 0;
}

s32 ModeMgr::RequestReload(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestReload(player);
    }
    return 0;
}

void ModeMgr::SetMenuBlocked(s32 player, bool blocked) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetMenuBlocked(player, blocked);
    }
}

s32 ModeMgr::StopMenuTint(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->StopMenuTint(player);
    }
    return 0;
}

s32 ModeMgr::RequestMenuOpen(s32 player, s32 open) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMenuOpen(player, open);
    }
    return 0;
}

s32 ModeMgr::SetHelpDoneScript(s32 player, s32 scriptId) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetHelpDoneScript(player, scriptId);
    }
    return 0;
}

s32 ModeMgr::SetHelpMessage(s32 player, s32 messageId, Pokemon *firstCharacter, Pokemon *secondCharacter,
                            Pokemon *thirdCharacter) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetHelpMessage(player, messageId, firstCharacter, secondCharacter, thirdCharacter);
    }
    return 0;
}

s32 ModeMgr::AddMessagePair(s32 player, Pokemon *firstCharacter, Pokemon *secondCharacter) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->AddMessagePair(player, firstCharacter, secondCharacter);
    }
    return 0;
}

void ModeMgr::NopModeBase(s32 player, s32 unused) {
    if (mCurrentMode != NULL) {
        mCurrentMode->NopModeBase(player, unused);
    }
}

s32 ModeMgr::GetPlayerTrialTime(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetPlayerTrialTime(player);
    }
    return 0;
}

s32 ModeMgr::GetTrialRemovedCount(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetTrialRemovedCount(player);
    }
    return 0;
}

void ModeMgr::AddTrialScore(s32 player, s32 score) {
    if (mCurrentMode != NULL) {
        mCurrentMode->AddTrialScore(player, score);
    }
}

s32 ModeMgr::GetTrialScore(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetTrialScore(player);
    }
    return 0;
}

s32 ModeMgr::IsKeepingBestResults(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsKeepingBestResults(player);
    }
    return 0;
}

s32 ModeMgr::GetCompeTimer(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetCompeTimer(player);
    }
    return 0;
}

s32 ModeMgr::GetCompeScore(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetCompeScore(player);
    }
    return 0;
}

s32 ModeMgr::IsCompeRunning(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsCompeRunning(player);
    }
    return 0;
}

s32 ModeMgr::CancelCompe(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->CancelCompe(player);
    }
    return 0;
}

s32 ModeMgr::RequestCompe(s32 player, s32 scriptId) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestCompe(player, scriptId);
    }
    return 0;
}

s32 ModeMgr::RequestIndexedMapChangeNoScript(s32 player, s32 mapIndex, s32 recordIndex) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestIndexedMapChangeNoScript(player, mapIndex, recordIndex);
    }
    return 0;
}

s32 ModeMgr::RequestMapChangeByName(s32 player, s32 mapId, const char *recordName, s32 exitKind) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMapChangeByName(player, mapId, recordName, exitKind);
    }
    return 0;
}

s32 ModeMgr::RequestMapChangeWithCharacter(s32 player, s32 mapId, Pokemon *character, bool fades,
                                           u8 isolatesCharacter) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMapChangeWithCharacter(player, mapId, character, fades, isolatesCharacter);
    }
    return 0;
}

s32 ModeMgr::StartSoloAction(s32 player, s32 memberIndex) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->StartSoloAction(player, memberIndex);
    }
    return 0;
}

s32 ModeMgr::RequestMemberAsk(s32 player, u32 memberIndex, s32 enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMemberAsk(player, memberIndex, enabled);
    }
    return 0;
}

void ModeMgr::RequestExit() {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestExit();
    }
}

void ModeMgr::UnfreezeMap() {
    if (mCurrentMode != NULL) {
        mCurrentMode->UnfreezeMap();
    }
}

void ModeMgr::FreezeMapUpdate() {
    if (mCurrentMode != NULL) {
        mCurrentMode->FreezeMapUpdate();
    }
}

void ModeMgr::FreezeMap() {
    if (mCurrentMode != NULL) {
        mCurrentMode->FreezeMap();
    }
}

void ModeMgr::FinishDeliveryMission() {
    if (mCurrentMode != NULL) {
        mCurrentMode->FinishDeliveryMission();
    }
}

void ModeMgr::FinishAndStartMission(s32 missionId, s32 arg) {
    if (mCurrentMode != NULL) {
        mCurrentMode->FinishAndStartMission(missionId, arg);
    }
}

void ModeMgr::FinishMission() {
    if (mCurrentMode != NULL) {
        mCurrentMode->FinishMission();
    }
}

void ModeMgr::FinishMissionAndChangeMap(s32 mapIndex, s32 recordIndex) {
    if (mCurrentMode != NULL) {
        mCurrentMode->FinishMissionAndChangeMap(mapIndex, recordIndex);
    }
}

void ModeMgr::RequestMission(s32 missionId, s32 missionInfoIndex) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestMission(missionId, missionInfoIndex);
    }
}

s32 ModeBase::GetReleaseCount(s32 player) {
    return 0;
}

s32 ModeBase::RequestMenu(s32 request, s32 requestArg1, s32 requestArg2, s32 requestArg3) {
    return 0;
}

void ModeBase::SetRestartScript(s32 player) {}

BOOL ModeBase::IsHealDone(s32 player) {
    return TRUE;
}

void ModeBase::AddHealAmount(s32 player, s32 amount, bool showsEffect) {}

u8 ModeBase::IsMenuSaveEnabled() {
    return 1;
}

void ModeBase::SetMenuSaveEnabled(bool value) {}

void ModeBase::SetHpGaugeShowNowRequested(bool requested) {}

void ModeBase::SetMessageCharacter(Character *character) {}

void ModeBase::SetMessagesDisabled(bool disabled) {}

void ModeBase::SetTouchDragDisabled(bool disabled) {}

void ModeBase::SetMenuOpenMode(s32 openMode) {}

void ModeBase::RequestStaffroll(s32 player) {}

s32 ModeBase::IsSaveDone() {
    return 0;
}

s32 ModeBase::RequestSave(s32 saveKind, s32 saveArgument) {
    return 0;
}

void ModeBase::ResetCameraToPlayer(s32 player, s32 frames) {}

s32 ModeBase::IsScreenTelopDone() {
    return 0;
}

void ModeBase::StartScreenTelop(s32 rowId, s32 variant) {}

s32 ModeBase::IsPointOnCaptureMenu(s32 x, s32 y) {
    return 0;
}

s32 ModeBase::IsCaptureTimed(s32 player) {
    return 0;
}

s32 ModeBase::GetCaptureTime(s32 player) {
    return 0;
}

s32 ModeBase::RequestRemoveMember(s32 player, u32 memberIndex) {
    return 0;
}

s32 ModeBase::GetBaseSoundSeqId() {
    return mSoundSeqId;
}

s32 ModeBase::GetSoundSeqId() {
    return mSoundSeqId;
}

void ModeBase::RequestCaptureEnd(s32 player) {}

void ModeBase::func_v80(s32 player) {}

s32 ModeBase::func_v79(s32 player) {
    return 0;
}

s32 ModeBase::func_v78(s32 player, Pokemon *character) {
    return 0;
}

s32 ModeBase::AddUsedPokemon(s32 player, Pokemon *character, s32 entryKind) {
    return 0;
}

s32 ModeBase::PickLineupPokemon(s32 player, Pokemon *character) {
    return 0;
}

void ModeBase::SetCaptureBlockScript(s32 player, s32 scriptId) {}

void ModeBase::SetMenuCloseScript(s32 player, s32 scriptId) {}

s32 ModeBase::GetDelayedScript(s32 player) {
    return 0;
}

void ModeBase::SetDelayedScript(s32 player, s32 scriptId, s32 delayFrames) {}

s32 ModeBase::GetIdleScript(s32 player) {
    return 0;
}

void ModeBase::SetIdleScript(s32 player, s32 scriptId, s32 delayFrames, bool cancelsOnMove) {}

s32 ModeBase::GetCaptureEndScript(s32 player) {
    return 0;
}

void ModeBase::SetCaptureEndScript(s32 player, s32 scriptId, bool keepsScript) {}

void ModeBase::RequestHelpDone(s32 player) {}

u8 ModeBase::IsTrialRequested(s32 player) {
    return FALSE;
}

u8 ModeBase::IsCaptureRequested(s32 player) {
    return FALSE;
}

s32 ModeBase::IsIdle(s32 player) {
    return 0;
}

void ModeBase::RequestEffects(s32 player, s32 effectCount) {}

void ModeBase::RequestItem(s32 player, s32 itemKind) {}

void ModeBase::RequestMissionClearTelop(s32 player, s32 requested) {}

s32 ModeBase::IsTelopDone(s32 player) {
    return 1;
}

void ModeBase::RequestTelop(s32 player, s32 telopCode) {}

Unk020346f0J *ModeBase::GetCompeResult(s32 player) {
    return NULL;
}

Unk020346f0F *ModeBase::GetTrialResult(s32 player) {
    return NULL;
}

s32 ModeBase::RequestTrial(TrialParams *params) {
    return 0;
}

CaptureResults *ModeBase::GetCaptureResult(s32 player) {
    return NULL;
}

s32 ModeBase::RequestCapture(CaptureRequest *request) {
    return 0;
}

CaptureRequest ModeBase::MakeCaptureRequest(const Vec3 *pos, Pokemon *character) {
    return CaptureRequest();
}

s32 ModeBase::SetFreezeFlag4(s32 frozen) {
    return frozen;
}

s32 ModeBase::SetEnabledFlag4(s32 enabled) {
    return enabled;
}

s32 ModeBase::SetEnabledFlag2(s32 enabled) {
    return enabled;
}

s32 ModeBase::SetEnabledFlag1(s32 enabled) {
    return enabled;
}

s32 ModeBase::SetCaptureMenuLocked(s32 player, s32 locked) {
    return 0;
}

s32 ModeBase::SetMenuItem18Enabled(s32 player, s32 enabled) {
    return 0;
}

s32 ModeBase::SetMenuItem19Enabled(s32 player, s32 enabled) {
    return 0;
}

s32 ModeBase::SetupCaptureMenuButtons(s32 player) {
    return 0;
}

s32 ModeBase::CloseLocalMenu(s32 player) {
    return 0;
}

s32 ModeBase::OpenPlayerNoteTapMenu(s32 player) {
    return 0;
}

s32 ModeBase::OpenPlayerCaptureMenu(s32 player) {
    return 0;
}

s32 ModeBase::ShowCharacterInMenu(s32 player, Pokemon *character) {
    return 0;
}

s32 ModeBase::RequestReload(s32 player) {
    return 0;
}

void ModeBase::SetMenuBlocked(s32 player, bool blocked) {}

s32 ModeBase::StopMenuTint(s32 player) {
    return 1;
}

s32 ModeBase::RequestMenuOpen(s32 player, s32 open) {
    return 0;
}

s32 ModeBase::SetHelpDoneScript(s32 player, s32 scriptId) {
    return 0;
}

s32 ModeBase::SetHelpMessage(s32 player, s32 messageId, Pokemon *firstCharacter, Pokemon *secondCharacter,
                             Pokemon *thirdCharacter) {
    return 0;
}

s32 ModeBase::AddMessagePair(s32 player, Pokemon *firstCharacter, Pokemon *secondCharacter) {
    return 0;
}

void ModeBase::NopModeBase(s32 player, s32 unused) {}

s32 ModeBase::GetPlayerTrialTime(s32 player) {
    return 0;
}

s32 ModeBase::GetTrialRemovedCount(s32 player) {
    return 0;
}

void ModeBase::AddTrialScore(s32 player, s32 score) {}

s32 ModeBase::GetTrialScore(s32 player) {
    return 0;
}

s32 ModeBase::IsKeepingBestResults(s32 player) {
    return 0;
}

s32 ModeBase::GetCompeTimer(s32 player) {
    return 0;
}

s32 ModeBase::GetCompeScore(s32 player) {
    return 0;
}

s32 ModeBase::IsCompeRunning(s32 player) {
    return 0;
}

s32 ModeBase::CancelCompe(s32 player) {
    return 0;
}

s32 ModeBase::RequestCompe(s32 player, s32 scriptId) {
    return 0;
}

s32 ModeBase::RequestIndexedMapChangeNoScript(s32 player, s32 mapIndex, s32 recordIndex) {
    return 0;
}

s32 ModeBase::RequestMapChangeByName(s32 player, s32 mapId, const char *recordName, s32 exitKind) {
    return 0;
}

s32 ModeBase::RequestMapChangeWithCharacter(s32 player, s32 mapId, Pokemon *character, bool fades,
                                            u8 isolatesCharacter) {
    return 0;
}

s32 ModeBase::StartSoloAction(s32 player, s32 memberIndex) {
    return 0;
}

s32 ModeBase::RequestMemberAsk(s32 player, u32 memberIndex, s32 enabled) {
    return 0;
}

void ModeBase::RequestExit() {}

void ModeBase::UnfreezeMap() {}

void ModeBase::FreezeMapUpdate() {}

void ModeBase::FreezeMap() {}

void ModeBase::FinishDeliveryMission() {}

void ModeBase::FinishAndStartMission(s32 missionId, s32 arg) {}

void ModeBase::FinishMission() {}

void ModeBase::FinishMissionAndChangeMap(s32 mapIndex, s32 recordIndex) {}

s32 ModeBase::SetPlayerDragVisible(s32 player, u8 visible) {
    return 1;
}

void Obj::AnimateObj() {
    AdvanceObjAnim(this);
}

void Obj::UpdateObj() {}

#pragma thumb off
