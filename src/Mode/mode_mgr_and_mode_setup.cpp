#include "Mode/mode_mgr_classes.h"
#include "Title/title_mode_and_file_select.h"
#include "Field/field_mode.h"
#include "Nameselect/nameselect_mode.h"
#include "Distselect/distselect_mode.h"
#include "CheckSystem/check_system_mode.h"
#include "Dictionary/dictionary_mode.h"
#include "Warning/warning_mode.h"
#include "Staffroll/staffroll_mode.h"
#include "Travel/travel_mode.h"
#include "Letter/letter_mode.h"
#include "SaveComplete/save_complete_mode.h"
#include "Copyright/copyright_mode.h"
#include "Commu/commu_mode.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Graphics/call_queue.h"
#include "Menu/hp_gauge.h"
#include "registers.h"
#include "Message/text_printer.h"
#include "Graphics/screen_fade.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "Mode/mode_bank.h"
#include "cpu_copy_fill.h"
#include "Item/item.h"
#include "Trial/trial_ctor_and_characters.h"
#include "Sprite/obj_mgr_construct.h"
#include "overlay_load_start_and_unload.h"
#include "display_mode_and_brightness.h"
#include "sound_channel_alarm_and_capture_locks.h"
#include "sound_sequence_players.h"
#include "Character/character_mgr.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/play_stats_get.h"
#include "Mission/mission_file_load.h"
#include "Mission/mission_data_and_triggers.h"
#include "Memory/region_alloc.h"
#include "Memory/range_allocator.h"
#include "Graphics/bg_handle_table_add_remove.h"
#include "Map/map.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Trial/trial_map_setup.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Menu/menu_screens.h"
#include "Trial/trial_start_spawns_conditions.h"
#include "Item/item_table.h"
#include "Mode/sound_mgr_and_game.h"
#include "Player/player_states_and_movement.h"
#include "Script/script_commands.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_talk.h"
#include "Memory/region_allocator_global.h"
#include "Memory/range_allocator_global.h"
#include "Graphics/bg_handle_table.h"
#include "Graphics/line_scroll_mgr_calls.h"
#include "Character/script_control_and_microphone.h"
#include "Sound/stream_and_waza_sound.h"
#include "Sound/sound_mgr.h"
#include "Camera/camera.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Sprite/obj_draw.h"
#include "Mode/unread_value_table.h"
#include "Message/menu_font_load.h"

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
ModeMgr *gModeMgr;

CaptureRequest::CaptureRequest() {
    CaptureRequestEntry *entry = mPokemon.mEntries;
    CaptureRequestEntry *unusedEnd = &mPokemon.mEntries[8];
    do {
        entry->mHandle.mCharacter = 0;
        entry++;
    } while (entry != &mPokemon.mEntries[8]);
}

CaptureRequest::CaptureRequest(const CaptureRequest &source) {
    s32 i;
    CaptureRequestEntry *entry = mPokemon.mEntries;
    do {
        entry->mHandle.mCharacter = 0;
        entry++;
    } while (entry != &mPokemon.mEntries[8]);
    mPartyIndex = source.mPartyIndex;
    mCaptureMapId = source.mCaptureMapId;
    mTimeLimit = source.mTimeLimit;
    mPokemonCount = source.mPokemonCount;
    mPosition.x = source.mPosition.x;
    mPosition.y = source.mPosition.y;
    mPosition.z = source.mPosition.z;
    mEncountTextId = source.mEncountTextId;
    mEncountSpeciesNo = source.mEncountSpeciesNo;
    mClearMessageId = source.mClearMessageId;
    mCaptureSeqId = source.mCaptureSeqId;
    mEncountKind = source.mEncountKind;
    mIcon18Forbidden = source.mIcon18Forbidden;
    mNoPartners = source.mNoPartners;
    mSkipsJoinParty = source.mSkipsJoinParty;
    mExperienceDisabled = source.mExperienceDisabled;
    mUsesRevive = source.mUsesRevive;
    mForcedCapture = source.mForcedCapture;
    mDeletesCaptured = source.mDeletesCaptured;
    mRecordsNewPokemon = source.mRecordsNewPokemon;
    mShowsNewPokemon = source.mShowsNewPokemon;
    mUnk_2f = source.mUnk_2f;
    for (i = 0; i < 8; i++) {
        mPokemon.mEntries[i].mSpecies = source.mPokemon.mEntries[i].mSpecies;
        mPokemon.mEntries[i].mHeading = source.mPokemon.mEntries[i].mHeading;
        mPokemon.mEntries[i].mNotRemovable = source.mPokemon.mEntries[i].mNotRemovable;
        mPokemon.mEntries[i].mHasCharacter = source.mPokemon.mEntries[i].mHasCharacter;
        EnumInt character = (EnumInt) source.mPokemon.mEntries[i].mHandle.mCharacter;
        EnumInt serial = (EnumInt) source.mPokemon.mEntries[i].mHandle.mSerial;
        mPokemon.mEntries[i].mHandle.mCharacter = (Character *) character;
        mPokemon.mEntries[i].mHandle.mSerial = serial;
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

void CreateModeFactories(ModeMgr *modeMgr) {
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

void RequestNextFactory(ModeMgr *modeMgr, FactoryBase *factory) {
    modeMgr->mNextFactory = factory;
}

void RequestFirstFactory(ModeMgr *modeMgr, FactoryBase *factory) {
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
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG_BANKS, value);
    bank.mBgBank = value;
}

void SetObjBank(ModeBank &bank, s32 value) {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_OBJ_BANKS, value);
    bank.mObjBank = value;
}

void SetBgExtPlttBank(ModeBank &bank, s32 value) {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG_EXT_PALETTE_BANKS, value);
    bank.mBgExtPlttBank = value;
}

void SetTexBank(ModeBank &bank, s32 value) {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_TEXTURE_BANKS, value);
    bank.mTexBank = value;
}

void SetTexPlttBank(ModeBank &bank, s32 value) {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_TEXTURE_PALETTE_BANKS, value);
    bank.mTexPlttBank = value;
}

void SetSubBgBank(ModeBank &bank, s32 value) {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_SUB_BG_BANKS, value);
    bank.mSubBgBank = value;
}

void SetSubObjBank(ModeBank &bank, s32 value) {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_SUB_OBJ_BANKS, value);
    bank.mSubObjBank = value;
}

void SetSubBgExtPlttBank(ModeBank &bank, s32 value) {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_SUB_BG_EXT_PALETTE_BANKS, value);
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

// Queues the calls that clear video memory, both OAMs and both palettes.
void QueueClearVideoMemory(ModeBank &bank) {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_LCDC_BANKS, 0x1ff);
    s32 clearFunc = (s32) ClearMemoryFast;
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_FUNCTION_TWO_ARGS, clearFunc, 0x6800000, 0xa4000);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_LCDC_BANKS);
    EnumInt regionSize = (EnumInt) 0x400;
    EnumInt oamValue = (EnumInt) 0xc0;
    s32 fillFunc = (s32) FillMemoryFast;
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, fillFunc, 0x7000000, oamValue, regionSize);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_FUNCTION_TWO_ARGS, clearFunc, 0x5000000, regionSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, fillFunc, 0x7000400, oamValue, regionSize);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_FUNCTION_TWO_ARGS, clearFunc, 0x5000400, regionSize);
}

// Queues the calls that release the video memory banks from their uses.
void QueueDisableVramBanks(ModeBank *bank) {
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_MAIN_BG_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_MAIN_OBJ_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_MAIN_BG_EXT_PALETTE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_MAIN_OBJ_EXT_PALETTE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_TEXTURE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_TEXTURE_PALETTE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_CLEAR_IMAGE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_SUB_BG_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_SUB_OBJ_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_SUB_BG_EXT_PALETTE_BANKS);
    gCallQueue->QueueCall(QUEUED_CALL_DISABLE_SUB_OBJ_EXT_PALETTE_BANKS);
}

inline ModeSoundLoad::~ModeSoundLoad() {}

inline PlayStats::PlayStats() {
    gPlayStats = this;
}

inline PlayStats::~PlayStats() {
    gPlayStats = NULL;
}

inline LineScrollMgr::~LineScrollMgr() {
    gLineScrollMgr = NULL;
}

ModeMgr::ModeMgr() : mCurrentMode(NULL), mCurrentFactory(NULL), mNextFactory(NULL) {
    mResetEnabled = 1;
    mSleepEnabled = 1;
    mPauseTimer = 0;
    mPauseDelayTimer = 0;
    mPendingPauseFrameCount = 0;
    gModeMgr = this;
    gCallQueue->QueueCall(QUEUED_CALL_TURN_ON_MAIN_DISPLAY);
    gCallQueue->QueueCall(QUEUED_CALL_TURN_ON_SUB_DISPLAY);
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, 16);
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, 16);
    StartMainScreenFadeToWhite(0);
    StartSubScreenFadeToWhite(0);
}

ModeMgr::~ModeMgr() {
    if (mCurrentMode != NULL) {
        delete mCurrentMode;
    }
    gModeMgr = NULL;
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
    UpdateScreenFadesAndVolume();
    UpdateMicrophoneHistory(&mMicrophoneHistory);
    UpdateLineScrolls(&mLineScrollMgr);
}

s32 ModeMgr::SetPlayerDragVisible(s32 player, BOOL visible) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetPlayerDragVisible(gGameData->mPlayerInputIndices[player], visible);
        return visible;
    }
    return 0;
}

BOOL ModeMgr::SetPlayerPriorityLimitRaised(s32 player, BOOL raised) {
    if (mCurrentMode != NULL) {
        s32 inputIndex = gGameData->mPlayerInputIndices[player];
        if (raised != 0) {
            mCurrentMode->SetPlayerPriorityLimit(inputIndex, 7);
        } else {
            mCurrentMode->SetPlayerPriorityLimit(inputIndex, 3);
        }
        return raised;
    }
    return FALSE;
}

BOOL ModeMgr::SetAllPriorityLimitsRaised(BOOL raised) {
    s32 count = gGameData->mPlayerCount;
    s32 player = 0;
    for (; player < count; player++) {
        SetPlayerPriorityLimitRaised(player, raised);
    }
    return raised;
}

BOOL ModeMgr::SetMenuPriorityLimitRaised(s32 player, BOOL raised) {
    if (mCurrentMode != NULL) {
        s32 inputIndex = gGameData->mPlayerInputIndices[player];
        if (raised != 0) {
            mCurrentMode->SetPlayerPriorityLimit(inputIndex, 7);
        } else {
            mCurrentMode->SetPlayerPriorityLimit(inputIndex, 3);
        }
        return raised;
    }
    return FALSE;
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
        EnumInt none = (EnumInt) -1;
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
        if (IsSoundGroupLoaded(groupNo) != FALSE) {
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
    if (IsSoundGroupLoadedAsKind(kind, groupNo) == FALSE && mKindHeapStates[kind] != -1) {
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
    if (SetSoundGroup(3, groupNo) == FALSE) {
        ReloadSoundGroupsBeforeKind(3);
        SetSoundGroup(3, groupNo);
    }
}

// Starts a sequence with its group; if that fails, rebuilds the groups and tries again.
void ModeSoundLoad::StartSoundSeqWithGroup(s32 groupNo, s32 seqNo, s32 fadeFrames) {
    LoadKind3SoundGroup(groupNo);
    seqNo &= 0xffff0fff;
    if (StartSoundSeq(gSound, seqNo, fadeFrames) == FALSE) {
        gModeMgr->ResetSoundGroups();
        gModeMgr->LoadKind0SoundGroup(GROUP_COMMON);
        gModeMgr->LoadKind0SoundGroup(GROUP_SYSTEM);
        gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
        LoadKind3SoundGroup(groupNo);
        StartSoundSeq(gSound, seqNo, fadeFrames);
    }
}

s32 ModeSoundLoad::StopModeSoundSeq(s32 fadeFrames) {
    return StopSoundSeq(gSound, fadeFrames);
}

BOOL ModeSoundLoad::IsModeSoundSeqPlaying() {
    return IsSoundSeqPlaying(gSound);
}

void ModeBase::SetOverrideSoundSeq(s32 groupNo, s32 seqNo) {
    mSoundSeqId = groupNo;
    gModeMgr->StartSoundSeqWithGroup(groupNo, seqNo, 0);
}

void ModeBase::SetBaseSoundSeq(s32 groupNo, s32 seqNo) {
    mSoundSeqId = groupNo;
    gModeMgr->StartSoundSeqWithGroup(groupNo, seqNo, 0);
}

void ModeBase::StartSoundSeqById(s32 seqId, s32 fadeFrames) {
    mSoundSeqId = seqId;
    gModeMgr->StartSoundSeqWithGroup((u32) seqId >> 16, seqId & 0xffff, fadeFrames);
}

void ModeBase::StopCurrentSoundSeq(s32 fadeFrames) {
    mSoundSeqId = -0x10000;
    gModeMgr->StopModeSoundSeq(fadeFrames);
}

void ModeBase::RequestMission(s32 missionId, s32 missionInfoIndex) {
    volatile MissionRequest request;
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
        SetupStartMembers((*(GameData **) &gGameData)->mParties + player, TRUE);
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
    game->mNextMissionInfoIndex = missionInfoIndex;
    game->mNextMapId = request.mMapId;
    game->mNextIsFreeMode = request.mIsFreeMode;
    game->mUnk_7429 = request.mUnk_0d;
}

void ModeMgr::SetupGameForMission(s32 missionId) {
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

BOOL ModeMgr::RequestMenu(s32 request, s32 requestArg1, s32 requestArg2, s32 requestArg3) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMenu(request, requestArg1, requestArg2, requestArg3);
    }
    return FALSE;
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

BOOL ModeMgr::IsMenuSaveEnabled() {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsMenuSaveEnabled();
    }
    return TRUE;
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

BOOL ModeMgr::IsSaveDone() {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsSaveDone();
    }
    return FALSE;
}

BOOL ModeMgr::RequestSave(s32 saveKind, s32 saveArgument) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestSave(saveKind, saveArgument);
    }
    return FALSE;
}

void ModeMgr::ResetCameraToPlayer(s32 player, s32 frames) {
    if (mCurrentMode != NULL) {
        mCurrentMode->ResetCameraToPlayer(player, frames);
    }
}

BOOL ModeMgr::IsPointOnCaptureMenu(s32 x, s32 y) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsPointOnCaptureMenu(x, y);
    }
    return FALSE;
}

BOOL ModeMgr::IsScreenTelopDone() {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsScreenTelopDone();
    }
    return FALSE;
}

void ModeMgr::StartScreenTelop(s32 rowId, s32 variant) {
    if (mCurrentMode != NULL) {
        mCurrentMode->StartScreenTelop(rowId, variant);
    }
}

BOOL ModeMgr::IsCaptureTimed(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsCaptureTimed(player);
    }
    return FALSE;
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

void ModeMgr::RequestLineupToggle(s32 player) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestLineupToggle(player);
    }
}

BOOL ModeMgr::HideMenuCapturePokemon(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->HideMenuCapturePokemon(player);
    }
    return FALSE;
}

BOOL ModeMgr::ShowMenuCapturePokemon(s32 player, Pokemon *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->ShowMenuCapturePokemon(player, character);
    }
    return FALSE;
}

BOOL ModeMgr::AddUsedPokemon(s32 player, Pokemon *character, s32 entryKind) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->AddUsedPokemon(player, character, entryKind);
    }
    return FALSE;
}

BOOL ModeMgr::PickLineupPokemon(s32 player, Pokemon *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->PickLineupPokemon(player, character);
    }
    return FALSE;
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

BOOL ModeMgr::IsTrialRequested(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsTrialRequested(player);
    }
    return FALSE;
}

BOOL ModeMgr::IsCaptureRequested(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsCaptureRequested(player);
    }
    return FALSE;
}

BOOL ModeMgr::IsIdle(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsIdle(player);
    }
    return FALSE;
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

void ModeMgr::RequestMissionClearTelop(s32 player, BOOL requested) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestMissionClearTelop(player, requested);
    }
}

BOOL ModeMgr::IsTelopDone(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsTelopDone(player);
    }
    return TRUE;
}

void ModeMgr::RequestTelop(s32 player, s32 telopCode) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestTelop(player, telopCode);
    }
}

CompeResult *ModeMgr::GetCompeResult(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetCompeResult(player);
    }
    return NULL;
}

TrialResult *ModeMgr::GetTrialResult(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetTrialResult(player);
    }
    return NULL;
}

BOOL ModeMgr::RequestTrial(TrialParams *params) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestTrial(params);
    }
    return FALSE;
}

CaptureResults *ModeMgr::GetCaptureResult(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->GetCaptureResult(player);
    }
    return NULL;
}

BOOL ModeMgr::RequestCapture(CaptureRequest *request) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestCapture(request);
    }
    return FALSE;
}

CaptureRequest ModeMgr::MakeCaptureRequest(const Vec3 *pos, Character *character) {
    return mCurrentMode != NULL ? mCurrentMode->MakeCaptureRequest(pos, character) : MakeCaptureRequest(pos, character);
}

BOOL ModeMgr::SetFreezeFlag4(BOOL frozen) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetFreezeFlag4(frozen);
    }
    return FALSE;
}

BOOL ModeMgr::SetEnabledFlag4(BOOL enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetEnabledFlag4(enabled);
    }
    return FALSE;
}

BOOL ModeMgr::SetEnabledFlag2(BOOL enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetEnabledFlag2(enabled);
    }
    return FALSE;
}

BOOL ModeMgr::SetEnabledFlag1(BOOL enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetEnabledFlag1(enabled);
    }
    return FALSE;
}

BOOL ModeMgr::SetCaptureMenuLocked(s32 player, BOOL locked) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetCaptureMenuLocked(player, locked);
    }
    return FALSE;
}

BOOL ModeMgr::SetMenuItem18Enabled(s32 player, BOOL enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetMenuItem18Enabled(player, enabled);
    }
    return FALSE;
}

BOOL ModeMgr::SetMenuItem19Enabled(s32 player, BOOL enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetMenuItem19Enabled(player, enabled);
    }
    return FALSE;
}

BOOL ModeMgr::SetupCaptureMenuButtons(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetupCaptureMenuButtons(player);
    }
    return FALSE;
}

BOOL ModeMgr::CloseLocalMenu(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->CloseLocalMenu(player);
    }
    return FALSE;
}

BOOL ModeMgr::OpenPlayerNoteTapMenu(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->OpenPlayerNoteTapMenu(player);
    }
    return FALSE;
}

BOOL ModeMgr::OpenPlayerCaptureMenu(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->OpenPlayerCaptureMenu(player);
    }
    return FALSE;
}

BOOL ModeMgr::ShowCharacterInMenu(s32 player, Character *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->ShowCharacterInMenu(player, character);
    }
    return FALSE;
}

BOOL ModeMgr::RequestReload(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestReload(player);
    }
    return FALSE;
}

void ModeMgr::SetMenuBlocked(s32 player, bool blocked) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetMenuBlocked(player, blocked);
    }
}

BOOL ModeMgr::StopMenuTint(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->StopMenuTint(player);
    }
    return FALSE;
}

BOOL ModeMgr::RequestMenuOpen(s32 player, BOOL open) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMenuOpen(player, open);
    }
    return FALSE;
}

BOOL ModeMgr::SetHelpDoneScript(s32 player, s32 scriptId) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetHelpDoneScript(player, scriptId);
    }
    return FALSE;
}

BOOL ModeMgr::SetHelpMessage(s32 player, s32 messageId, Character *firstCharacter, Character *secondCharacter,
                             Character *thirdCharacter) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->SetHelpMessage(player, messageId, firstCharacter, secondCharacter, thirdCharacter);
    }
    return FALSE;
}

BOOL ModeMgr::AddMessagePair(s32 player, Pokemon *firstCharacter, Pokemon *secondCharacter) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->AddMessagePair(player, firstCharacter, secondCharacter);
    }
    return FALSE;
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

BOOL ModeMgr::IsKeepingBestResults(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsKeepingBestResults(player);
    }
    return FALSE;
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

BOOL ModeMgr::IsCompeRunning(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->IsCompeRunning(player);
    }
    return FALSE;
}

BOOL ModeMgr::CancelCompe(s32 player) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->CancelCompe(player);
    }
    return FALSE;
}

BOOL ModeMgr::RequestCompe(s32 player, s32 scriptId) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestCompe(player, scriptId);
    }
    return FALSE;
}

BOOL ModeMgr::RequestIndexedMapChangeNoScript(s32 player, s32 mapIndex, s32 recordIndex) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestIndexedMapChangeNoScript(player, mapIndex, recordIndex);
    }
    return FALSE;
}

BOOL ModeMgr::RequestMapChangeByName(s32 player, s32 mapId, const char *recordName, s32 exitKind) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMapChangeByName(player, mapId, recordName, exitKind);
    }
    return FALSE;
}

BOOL ModeMgr::RequestMapChangeWithCharacter(s32 player, s32 mapId, Character *character, bool fades,
                                            u8 isolatesCharacter) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMapChangeWithCharacter(player, mapId, character, fades, isolatesCharacter);
    }
    return FALSE;
}

BOOL ModeMgr::StartSoloAction(s32 player, s32 memberIndex) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->StartSoloAction(player, memberIndex);
    }
    return FALSE;
}

BOOL ModeMgr::RequestMemberAsk(s32 player, u32 memberIndex, BOOL enabled) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->RequestMemberAsk(player, memberIndex, enabled);
    }
    return FALSE;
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

void ModeMgr::FinishAndStartMission(s32 missionId, s32 missionInfoIndex) {
    if (mCurrentMode != NULL) {
        mCurrentMode->FinishAndStartMission(missionId, missionInfoIndex);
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

BOOL ModeBase::RequestMenu(s32 request, s32 requestArg1, s32 requestArg2, s32 requestArg3) {
    return FALSE;
}

void ModeBase::SetRestartScript(s32 player) {}

BOOL ModeBase::IsHealDone(s32 player) {
    return TRUE;
}

void ModeBase::AddHealAmount(s32 player, s32 amount, bool showsEffect) {}

BOOL ModeBase::IsMenuSaveEnabled() {
    return TRUE;
}

void ModeBase::SetMenuSaveEnabled(bool value) {}

void ModeBase::SetHpGaugeShowNowRequested(bool requested) {}

void ModeBase::SetMessageCharacter(Character *character) {}

void ModeBase::SetMessagesDisabled(bool disabled) {}

void ModeBase::SetTouchDragDisabled(bool disabled) {}

void ModeBase::SetMenuOpenMode(s32 openMode) {}

void ModeBase::RequestStaffroll(s32 player) {}

BOOL ModeBase::IsSaveDone() {
    return FALSE;
}

BOOL ModeBase::RequestSave(s32 saveKind, s32 saveArgument) {
    return FALSE;
}

void ModeBase::ResetCameraToPlayer(s32 player, s32 frames) {}

BOOL ModeBase::IsScreenTelopDone() {
    return FALSE;
}

void ModeBase::StartScreenTelop(s32 rowId, s32 variant) {}

BOOL ModeBase::IsPointOnCaptureMenu(s32 x, s32 y) {
    return FALSE;
}

BOOL ModeBase::IsCaptureTimed(s32 player) {
    return FALSE;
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

void ModeBase::RequestLineupToggle(s32 player) {}

BOOL ModeBase::HideMenuCapturePokemon(s32 player) {
    return FALSE;
}

BOOL ModeBase::ShowMenuCapturePokemon(s32 player, Pokemon *character) {
    return FALSE;
}

BOOL ModeBase::AddUsedPokemon(s32 player, Pokemon *character, s32 entryKind) {
    return FALSE;
}

BOOL ModeBase::PickLineupPokemon(s32 player, Pokemon *character) {
    return FALSE;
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

BOOL ModeBase::IsTrialRequested(s32 player) {
    return FALSE;
}

BOOL ModeBase::IsCaptureRequested(s32 player) {
    return FALSE;
}

BOOL ModeBase::IsIdle(s32 player) {
    return FALSE;
}

void ModeBase::RequestEffects(s32 player, s32 effectCount) {}

void ModeBase::RequestItem(s32 player, s32 itemKind) {}

void ModeBase::RequestMissionClearTelop(s32 player, BOOL requested) {}

BOOL ModeBase::IsTelopDone(s32 player) {
    return TRUE;
}

void ModeBase::RequestTelop(s32 player, s32 telopCode) {}

CompeResult *ModeBase::GetCompeResult(s32 player) {
    return NULL;
}

TrialResult *ModeBase::GetTrialResult(s32 player) {
    return NULL;
}

BOOL ModeBase::RequestTrial(TrialParams *params) {
    return FALSE;
}

CaptureResults *ModeBase::GetCaptureResult(s32 player) {
    return NULL;
}

BOOL ModeBase::RequestCapture(CaptureRequest *request) {
    return FALSE;
}

CaptureRequest ModeBase::MakeCaptureRequest(const Vec3 *pos, Character *character) {
    return CaptureRequest();
}

BOOL ModeBase::SetFreezeFlag4(BOOL frozen) {
    return frozen;
}

BOOL ModeBase::SetEnabledFlag4(BOOL enabled) {
    return enabled;
}

BOOL ModeBase::SetEnabledFlag2(BOOL enabled) {
    return enabled;
}

BOOL ModeBase::SetEnabledFlag1(BOOL enabled) {
    return enabled;
}

BOOL ModeBase::SetCaptureMenuLocked(s32 player, BOOL locked) {
    return FALSE;
}

BOOL ModeBase::SetMenuItem18Enabled(s32 player, BOOL enabled) {
    return FALSE;
}

BOOL ModeBase::SetMenuItem19Enabled(s32 player, BOOL enabled) {
    return FALSE;
}

BOOL ModeBase::SetupCaptureMenuButtons(s32 player) {
    return FALSE;
}

BOOL ModeBase::CloseLocalMenu(s32 player) {
    return FALSE;
}

BOOL ModeBase::OpenPlayerNoteTapMenu(s32 player) {
    return FALSE;
}

BOOL ModeBase::OpenPlayerCaptureMenu(s32 player) {
    return FALSE;
}

BOOL ModeBase::ShowCharacterInMenu(s32 player, Character *character) {
    return FALSE;
}

BOOL ModeBase::RequestReload(s32 player) {
    return FALSE;
}

void ModeBase::SetMenuBlocked(s32 player, bool blocked) {}

BOOL ModeBase::StopMenuTint(s32 player) {
    return TRUE;
}

BOOL ModeBase::RequestMenuOpen(s32 player, BOOL open) {
    return FALSE;
}

BOOL ModeBase::SetHelpDoneScript(s32 player, s32 scriptId) {
    return FALSE;
}

BOOL ModeBase::SetHelpMessage(s32 player, s32 messageId, Character *firstCharacter, Character *secondCharacter,
                              Character *thirdCharacter) {
    return FALSE;
}

BOOL ModeBase::AddMessagePair(s32 player, Pokemon *firstCharacter, Pokemon *secondCharacter) {
    return FALSE;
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

BOOL ModeBase::IsKeepingBestResults(s32 player) {
    return FALSE;
}

s32 ModeBase::GetCompeTimer(s32 player) {
    return 0;
}

s32 ModeBase::GetCompeScore(s32 player) {
    return 0;
}

BOOL ModeBase::IsCompeRunning(s32 player) {
    return FALSE;
}

BOOL ModeBase::CancelCompe(s32 player) {
    return FALSE;
}

BOOL ModeBase::RequestCompe(s32 player, s32 scriptId) {
    return FALSE;
}

BOOL ModeBase::RequestIndexedMapChangeNoScript(s32 player, s32 mapIndex, s32 recordIndex) {
    return FALSE;
}

BOOL ModeBase::RequestMapChangeByName(s32 player, s32 mapId, const char *recordName, s32 exitKind) {
    return FALSE;
}

BOOL ModeBase::RequestMapChangeWithCharacter(s32 player, s32 mapId, Character *character, bool fades,
                                             u8 isolatesCharacter) {
    return FALSE;
}

BOOL ModeBase::StartSoloAction(s32 player, s32 memberIndex) {
    return FALSE;
}

BOOL ModeBase::RequestMemberAsk(s32 player, u32 memberIndex, BOOL enabled) {
    return FALSE;
}

void ModeBase::RequestExit() {}

void ModeBase::UnfreezeMap() {}

void ModeBase::FreezeMapUpdate() {}

void ModeBase::FreezeMap() {}

void ModeBase::FinishDeliveryMission() {}

void ModeBase::FinishAndStartMission(s32 missionId, s32 missionInfoIndex) {}

void ModeBase::FinishMission() {}

void ModeBase::FinishMissionAndChangeMap(s32 mapIndex, s32 recordIndex) {}

s32 ModeBase::SetPlayerDragVisible(s32 player, BOOL visible) {
    return 1;
}

#pragma thumb off
