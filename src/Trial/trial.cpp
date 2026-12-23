#include "Trial/trial.h"
#include "Trial/trial_ctor_and_characters.h"
#include "Trial/trial_start_spawns_conditions.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Map/map.h"
#include "Save/game_data.h"
#include "Character/control_set_wait.h"
#include "Character/control_remove.h"
#include "Character/character_handle_set.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Menu/menu_screens.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/file_init_and_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Sprite/billboard_position_colors.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Math/random_next.h"
#include "Math/vector_arithmetic.h"
#include "Trial/trial_map_commands.h"
#include "tick_counter_and_alarm_init.h"
#include "file_open_read_and_seek.h"
#include "Player/player_data.h"
#include "Mode/mode_mgr_classes.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "File/compressible_file.h"
#include "Trial/trial_command.h"
#include "Message/message_window.h"
#include "Message/message_window_show_close.h"
#include "Trial/trial_map_setup.h"
#include "Trial/trial_map_setup_skip.h"
#include "Math/random.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Player/player_states_and_movement.h"
#include "Sound/sound_mgr.h"
#include "Math/random_below.h"
#include "Character/character_handle_struct.h"
#include "Mission/mission_data_and_triggers.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Script/script_commands.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Sound/stream_and_waza_sound.h"
#include "Sound/current_sound_archive_wrapper.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Save/play_stats_add.h"
#include "Graphics/screen_fade.h"
#include "Weather/map_weather_layers.h"
#include "Menu/hp_gauge.h"
#include "Camera/map_camera_class.h"
#include "sound_heap_allocation_and_levels.h"
#include "sound_archive_data_loading.h"
#include "sound_archive_stream_player.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Message/message_text_mgr.h"
#include "Message/message_bitmap_class.h"

inline DemoArrow::DemoArrow() : EffectBase("demo/arrow.dat") {
    Vec3 position;
    mStandDesc = FindEffectBaseEntry(this, "standObjDesc");
    SetBillboardDataAndRestart(*this, mStandDesc);
    SetVec(&position, 0, 0, 0x800);
    SetBillboardPosition(*this, position);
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
    trial->mSoundSeqId = 0xffff0000;
    trial->mUseDemoPen = FALSE;
    trial->mUsedDemoPen = FALSE;
    trial->mArrow.mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    trial->mArrow.mScale.x = scale.x;
    trial->mArrow.mScale.y = scale.y;
    trial->mArrow.mScale.z = scale.z;
    for (i = 0; i < 16; i++) {
        trial->mConditions[i].mUsed = FALSE;
    }
    ClearRemovedRecords(trial);
    trial->mSpawnCount = 0;
    trial->mTrialCaptureCount = 0;
    trial->mLastPickGroup = NULL;
    trial->mSpawnGroup = NULL;
    trial->mSpawnInterval = 0;
    trial->mRemovedPerCut = 0;
    trial->mIntervalCut = 0;
    trial->mMinSpawnInterval = 0;
    trial->mCapturedSinceCutCount = 0;
    trial->mPendingHp = 0;
    trial->mHpTimer = 0;
    trial->mHpEffectOn = FALSE;
    trial->mExtraGroup = NULL;
    trial->mScore = 0;
    trial->mStartHp = -1;
    trial->mStartTime = -1;
    trial->mPlayFrames = 0;
    trial->mCaptureCount = 0;
    trial->mUnk_2f6 = 0;
    trial->mEnding = FALSE;
    trial->mEndDone = FALSE;
    trial->mMapActionRunning = FALSE;
    trial->mStarted = FALSE;
    trial->mSpawnLimit = 5;
    trial->mQuitState = QUIT_STATE_NONE;
    trial->mNextTrialId = 0;
}

// Saves the map manager's random value; a fixed-seed trial then reseeds it with a constant.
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
        mCaptureCount = params->mCarriedProgress.mCaptureCount;
    }
    EnumInt commandsIndex = (EnumInt) params->mTrialId;
    mCommands = gTrialData->mTable[commandsIndex].mCommands;
    EnumInt bestResultsIndex = (EnumInt) params->mTrialId;
    mKeepsBestResults = gTrialData->mTable[bestResultsIndex].mKeepsBestResults != 0 ? 1 : 0;
    EnumInt statsIndex = (EnumInt) params->mTrialId;
    mKeepsStats = gTrialData->mTable[statsIndex].mKeepsStats != 0 ? 1 : 0;
    mSavedMapSeed = gMapMgr->mRandom.mValue;
    EnumInt fixedSeedIndex = (EnumInt) params->mTrialId;
    if (gTrialData->mTable[fixedSeedIndex].mUseFixedSeed != 0) {
        MapMgr *mapMgr = gMapMgr;
        RandomState *random = &mapMgr->mRandom;
        random->mValue = 15;
        random->mSeed = random->mValue;
    }
    ResetTrial(this);
}

Trial::~Trial() {
    MapMgr *mapMgr = gMapMgr;
    RandomState *random;
    RandomState *sameRandom;
    random = &mapMgr->mRandom;
    sameRandom = random;
    random->mValue = mSavedMapSeed;
    sameRandom->mSeed = random->mValue;
    if (mMap != NULL) {
        ReleaseLoadedMap(gMapMgr, mMap);
    }
    ResetTrial(this);
    gModeMgr->StartScreenTelop(0, 0);
    if (mUseDemoPen != 0) {
        SetDemoPenEnabled(gInputMgr, FALSE);
    }
}

// Put every pinned character back at its stored x and z.
void UpdatePinnedCharacters(Trial *trial) {
    s32 i;
    for (i = 0; i < trial->mCharacterCount; i++) {
        Character *character = trial->mCharacters[i].mRef.GetCharacter();
        if (character != NULL && trial->mCharacters[i].mPinned != 0) {
            Vec3 position = *character->GetPosition();
            position.x = trial->mCharacters[i].mPinX;
            position.z = trial->mCharacters[i].mPinZ;
            character->SetPosition(&position);
        }
    }
}

void PinCharacter(Trial *trial, Map *map, s32 slot) {
    TrialCharacter *entry = &trial->mCharacters[slot - 1];
    Character *character = entry->mRef.GetCharacter();
    if (character != NULL) {
        SetWaitControl(gCharacterMgr, character);
        trial->mCharacters[slot - 1].mPinned = TRUE;
        trial->mCharacters[slot - 1].mPinX = character->GetPosition()->x;
        trial->mCharacters[slot - 1].mPinZ = character->GetPosition()->z;
    }
}

void MoveTrialCharacterToPoint(Trial *trial, Map *map, s32 slot, s32 offsetX, s32 offsetY, s32 commandArg3) {
    TrialCharacter *entry = &trial->mCharacters[slot - 1];
    Character *character = entry->mRef.GetCharacter();
    if (character != NULL) {
        Vec3 position;
        Vec3 origin = map->mOrigin;
        position.x = origin.x;
        position.y = origin.y;
        position.z = origin.z;
        position.x += (offsetX + 128) << 9;
        position.z += (96 - offsetY) << 9;
        RemoveActionControl(gCharacterMgr, character);
        character->StartMoveToPointState(&position, commandArg3);
        trial->mCharacters[slot - 1].mPinned = FALSE;
    }
}

void UnpinCharacter(Trial *trial, Map *map, s32 slot) {
    TrialCharacter *entry = &trial->mCharacters[slot - 1];
    Character *character = entry->mRef.GetCharacter();
    if (character != NULL) {
        RemoveActionControl(gCharacterMgr, character);
        character->SetRecordEffectState();
        trial->mCharacters[slot - 1].mPinned = FALSE;
    }
}

void StartCharacterLeaving(Trial *trial, Map *map, s32 slot, s32 stateValue) {
    TrialCharacter *entry = &trial->mCharacters[slot - 1];
    Character *character = entry->mRef.GetCharacter();
    if (character != NULL) {
        RemoveActionControl(gCharacterMgr, character);
        ((Pokemon *) character)->SetLeaveCenterEffectState(stateValue);
        trial->mCharacters[slot - 1].mLeaving = TRUE;
        trial->mCharacters[slot - 1].mPinned = FALSE;
    }
}

BOOL IsNoCharacterLeaving(Trial *trial, Map *map) {
    s32 i;
    for (i = 0; i < trial->mCharacterCount; i++) {
        if (IsCharacterHandleValid(&trial->mCharacters[i]) != FALSE && trial->mCharacters[i].mLeaving != 0) {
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
        Character *character = trial->mCharacters[i].mRef.GetCharacter();
        if (character != NULL && trial->mCharacters[i].mLeaving != 0 &&
            ((Pokemon *) character)->IsNotInLeaveCenterEffectState() != FALSE) {
            trial->mCharacters[i].mLeaving = FALSE;
            delete character;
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

// Runs one command of a trial and returns the command to run next
TrialCommand *ExecTrialCommand(Trial *trial, TrialCommand *command) {
    s32 value;
    s32 slot;
    Map *map;
    InputMgr *input;
    InputState *keys;
    InputState *onKeys;
    InputState *offKeys;
    InputState *enabledKeys;
    switch (command->mKind) {
        case TRIAL_COMMAND_START:
            trial->mStartPending = TRUE;
            if (command->mVariant == TRIAL_START_ROUND) {
                trial->mStartEffect = 8;
                trial->mStartEffectArg = command->mArg1;
            } else if (command->mVariant == TRIAL_START_COUNTDOWN_END) {
                trial->mStartEffect = 9;
                trial->mStartEffectArg = 0;
            } else if (command->mVariant == TRIAL_START_COUNTDOWN) {
                trial->mStartEffect = 1;
                trial->mStartEffectArg = 0;
            } else {
                trial->mStartEffect = 0;
            }
            trial->mHoldTimer = 0;
            command++;
            break;

        case TRIAL_COMMAND_HOLD:
            if (command->mVariant == TRIAL_HOLD_TIMED) {
                trial->mHoldTimer = command->mArg1;
                trial->mHeld = FALSE;
            } else if (command->mVariant == TRIAL_HOLD_UNTIL_RELEASED) {
                trial->mHoldTimer = 0;
                trial->mHeld = TRUE;
            } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                trial->mHoldTimer = 0;
                trial->mHeld = FALSE;
            }
            command++;
            break;

        case TRIAL_COMMAND_WAIT:
            trial->mCommandTimer = command->mArg1;
            command++;
            break;

        case TRIAL_COMMAND_ACTION:
            if (command->mVariant == ACTION_SUCCEED) {
                trial->mSucceeded = TRUE;
            } else if (command->mVariant == ACTION_FAIL) {
                trial->mFailed = TRUE;
            } else if (command->mVariant == ACTION_NEXT_TRIAL) {
                trial->mNextTrialId = command->mArg1;
                trial->mEndRequested = TRUE;
            } else if (command->mVariant == ACTION_END) {
                trial->mEndRequested = TRUE;
            }
            break;

        case TRIAL_COMMAND_CONDITION:

        case TRIAL_COMMAND_CONDITION_NOT:
            AddTrialCondition(trial, command->mKind, command->mVariant, command->mArg1, command->mArg2, command->mArg3);
            command++;
            break;

        case TRIAL_COMMAND_NOP:
            command++;
            break;

        case TRIAL_COMMAND_TIMER:
            if (command->mVariant == TRIAL_VARIANT_ON) {
                trial->mUseTimer = TRUE;
                trial->mTimeCountsUp = 0;
                trial->mMap->SetTimeLimit(command->mArg1 * 60);
                trial->mMap->SetTimeCountsUp(FALSE);
            } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                trial->mUseTimer = FALSE;
                trial->mTimeCountsUp = 0;
            } else if (command->mVariant == TRIAL_TIMER_COUNT_UP) {
                trial->mUseTimer = FALSE;
                trial->mTimeCountsUp = 1;
                trial->mMap->SetTimeLimit(command->mArg1 * 60);
                trial->mMap->SetTimeCountsUp(TRUE);
            }
            command++;
            break;

        case TRIAL_COMMAND_HP:
            if (command->mVariant == TRIAL_VARIANT_ON) {
                trial->mUseHp = TRUE;
                value = command->mArg1;
                if (value <= 0) {
                    value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[trial->mPlayerIndex]].mHpMax;
                }
                SetMenuHpGaugeHp(gMenuMgr, value);
                SetMenuHpGaugeHpMax(gMenuMgr, value);
            } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                trial->mUseHp = FALSE;
            } else if (command->mVariant == TRIAL_HP_SET_MAX) {
                value = command->mArg1;
                if (value == 0) {
                    value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mHpMax;
                }
                SetMenuHpGaugeHpMax(gMenuMgr, value);
            } else if (command->mVariant == TRIAL_HP_SET) {
                value = command->mArg1;
                if (value == 0) {
                    value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mHp;
                }
                SetMenuHpGaugeHp(gMenuMgr, value);
            }
            command++;

        case TRIAL_COMMAND_MESSAGE:
            if (command->mVariant != 21 && command->mVariant != 9 && command->mVariant != 10) {
                if (command->mVariant == TRIAL_MESSAGE_SHOW) {
                    ShowMessageWithArgs(6, command->mArg1, 0, 0, 0, 0);
                    map = trial->mMap;
                    map->mFgmFadeState = MAP_FGM_FADE_STATE_HALF;
                    map->mFgmFadeTimer = 30;
                    gModeMgr->SetMenuItem19Enabled(trial->mPlayerIndex, FALSE);
                    gModeMgr->SetMenuItem18Enabled(trial->mPlayerIndex, FALSE);
                } else if (command->mVariant == TRIAL_MESSAGE_CLOSE) {
                    CloseMessageWindow(6);
                    map = trial->mMap;
                    map->mFgmFadeState = MAP_FGM_FADE_STATE_IN;
                    map->mFgmFadeTimer = 30;
                    gModeMgr->SetMenuItem19Enabled(trial->mPlayerIndex, TRUE);
                    gModeMgr->SetMenuItem18Enabled(trial->mPlayerIndex, TRUE);
                }
            }
            command++;
            break;

        case TRIAL_COMMAND_FIRST_CHARACTER:

        case TRIAL_COMMAND_SECOND_CHARACTER:
            slot = command->mKind - 22;
            if (command->mVariant == TRIAL_CHARACTER_PIN) {
                PinCharacter(trial, trial->mMap, slot);
            } else if (command->mVariant == TRIAL_CHARACTER_MOVE_TO_POINT) {
                MoveTrialCharacterToPoint(trial, trial->mMap, slot, command->mArg1, command->mArg2, command->mArg3);
            } else if (command->mVariant == TRIAL_CHARACTER_UNPIN) {
                UnpinCharacter(trial, trial->mMap, slot);
            } else if (command->mVariant == TRIAL_CHARACTER_LEAVE) {
                StartCharacterLeaving(trial, trial->mMap, slot, command->mArg1);
            }
            command++;
            break;

        case TRIAL_COMMAND_INPUT:
            if (command->mVariant == TRIAL_VARIANT_OFF) {
                gInputMgr->mInput.mDisabled = TRUE;
                gInputMgr->mCaptureLineInput.mDisabled = TRUE;
            } else if (command->mVariant == TRIAL_VARIANT_ON) {
                input = gInputMgr;
                keys = &input->mInput;
                keys->mKeysDisabled = (input->mInput.mDisabled = FALSE);
                input = gInputMgr;
                keys = &input->mCaptureLineInput;
                enabledKeys = keys;
                keys->mKeysDisabled = (enabledKeys->mDisabled = FALSE);
            } else if (command->mVariant == TRIAL_INPUT_DISABLE_KEYS) {
                gInputMgr->mInput.mKeysDisabled = TRUE;
                gInputMgr->mCaptureLineInput.mKeysDisabled = TRUE;
            } else if (command->mVariant == TRIAL_INPUT_DEMO_PEN_OFF) {
                trial->mUseDemoPen = FALSE;
                SetDemoPenEnabled(gInputMgr, FALSE);
                input = gInputMgr;
                keys = &input->mInput;
                keys->mKeysDisabled = (input->mInput.mDisabled = FALSE);
                input = gInputMgr;
                keys = &input->mCaptureLineInput;
                offKeys = keys;
                keys->mKeysDisabled = (offKeys->mDisabled = FALSE);
            } else if (command->mVariant == TRIAL_INPUT_DEMO_PEN_START) {
                trial->mUseDemoPen = TRUE;
                trial->mUsedDemoPen = TRUE;
                SetDemoPenEnabled(gInputMgr, TRUE);
                StartDemoPen(gInputMgr, command->mArg1);
                input = gInputMgr;
                keys = &input->mInput;
                keys->mKeysDisabled = (input->mInput.mDisabled = FALSE);
                input = gInputMgr;
                keys = &input->mCaptureLineInput;
                onKeys = keys;
                keys->mKeysDisabled = (onKeys->mDisabled = FALSE);
            }
            command++;
            break;

        case TRIAL_COMMAND_SOUND:
            if (command->mVariant == TRIAL_SOUND_START_SEQ) {
                gModeMgr->StartSoundSeqById(command->mArg2, command->mArg3);
            } else if (command->mVariant == TRIAL_SOUND_STOP_SEQ) {
                gModeMgr->StopCurrentSoundSeq(command->mArg1);
            }
            command++;
            break;

        case TRIAL_COMMAND_REWIND:
            if (command->mVariant == TRIAL_REWIND_TO_START) {
                while ((command - 1)->mKind != TRIAL_COMMAND_START) {
                    command--;
                }
            }
            break;

        case TRIAL_COMMAND_PICK_MESSAGE:
            if (command->mVariant == TRIAL_VARIANT_ON) {
                trial->mMap->SetPickMessageHidden(FALSE);
            } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                trial->mMap->SetPickMessageHidden(TRUE);
            }
            command++;
            break;

        case TRIAL_COMMAND_LINE_TYPE_TIMER:
            if (command->mVariant == TRIAL_VARIANT_ON) {
                trial->mMap->SetLineTypeTimerEnabled(TRUE);
            } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                trial->mMap->SetLineTypeTimerEnabled(FALSE);
            }
            command++;
            break;
    }

    return command;
}

void SkipTrialMapSetup(Trial *trial) {
    TrialCommand *command;
    trial->mHasMap = FALSE;
    command = trial->mCommands;
    while (command->mKind != 3) {
        command++;
    }
    trial->mNextCommand = command;
}

// Runs a trial's map commands until another kind or a wait; returns the command it stopped at.
TrialCommand *ExecTrialMapCommands(Trial *trial, TrialCommand *command) {
    MapCreateParams params;
    TrialSpawnPick picks[32];
    s32 running;
    s32 pickCount;
    s32 j;
    s16 effect;
    s32 secondCount;
    s32 maxLineLength;

    // Spawns asked for by consecutive commands are collected and added together at the end.
    running = TRUE;
    params.mSpawnCount = 0;
    params.mSecondSpawnCount = 0;
    params.mUsesSmallEffectStore = running;
    params.mNeedsAllAtOnce = 0;
    params.mStartsDarkTinted = 0;
    params.mStartsGrayTinted = 0;
    params.mAddsTargetsToLineup = 0;
    params.mExperienceEnabled = 0;
    params.mClearMessageId = 0;
    params.mIsReleaseMap = 0;
    while (running) {
        switch (command->mKind) {
            case TRIAL_COMMAND_SPAWN:
                // Spawns placed at random around the middle of the map.
                if (command->mVariant == TRIAL_SPAWN_NEAR_MIDDLE ||
                    command->mVariant == TRIAL_SPAWN_NEAR_MIDDLE_NO_REPEAT) {
                    pickCount = PickTrialSpawns(trial, command->mVariant, command->mArg1, picks, command->mArg3);
                    for (j = 0; j < pickCount; j++) {
                        if (params.mSpawnCount < 8) {
                            params.mSpawns[params.mSpawnCount].mSpecies = picks[j].mSpecies;
                            params.mSpawns[params.mSpawnCount].mScore = picks[j].mScore;
                            params.mSpawns[params.mSpawnCount].mTimeBonus = picks[j].mTimeBonusSeconds * 60;
                            params.mSpawns[params.mSpawnCount].mPokemonFlags = 0;
                            params.mSpawns[params.mSpawnCount].mPosX = RandomSigned(&trial->mRandom, 96) << 9;
                            params.mSpawns[params.mSpawnCount].mPosY = 0;
                            params.mSpawns[params.mSpawnCount].mPosZ = RandomSigned(&trial->mRandom, 64) << 9;
                            params.mSpawns[params.mSpawnCount].mHeading = RADIANS_HALF_TURN;
                            params.mSpawns[params.mSpawnCount].mStaysCounted = 0;
                            params.mSpawnCount++;
                        }
                    }
                } else if (command->mVariant == TRIAL_SPAWN_INTERVAL_GROUP) {
                    // Start or stop a group that keeps spawning on an interval.
                    if (command->mArg2 > 0) {
                        trial->mSpawnGroup = gTrialData->mGroups + (command->mArg1 - FIRST_SPAWN_GROUP_ID);
                        trial->mSpawnTimer = 0;
                        trial->mSpawnInterval = command->mArg2;
                    } else {
                        trial->mSpawnGroup = NULL;
                    }
                } else if (command->mVariant == TRIAL_SPAWN_EXTRA_GROUP) {
                    if (command->mArg2 > 0) {
                        trial->mExtraGroup = gTrialData->mGroups + (command->mArg1 - FIRST_SPAWN_GROUP_ID);
                        trial->mExtraInterval = command->mArg2;
                        trial->mExtraRemaining = command->mArg3;
                    } else {
                        trial->mExtraGroup = NULL;
                    }
                } else if (command->mVariant == TRIAL_SPAWN_LINEUP) {
                    // Pokemon for the lineup.
                    secondCount = PickTrialSpawns(trial, command->mVariant, command->mArg1, picks, command->mArg3);
                    for (j = 0; j < secondCount; j++) {
                        if (params.mSpawnCount < 32) {
                            params.mSecondSpawns[params.mSecondSpawnCount].mSpecies = picks[j].mSpecies;
                            params.mSecondSpawns[params.mSecondSpawnCount].mIsPartner =
                                command->mArg1 == PARTNER_SPECIES_ID ? 1 : 0;
                            params.mSecondSpawns[params.mSecondSpawnCount].mMemberIndex = -1;
                            params.mSecondSpawnCount++;
                        }
                    }
                } else if (command->mVariant == TRIAL_SPAWN_PLACE_LAST) {
                    // Move the spawn just added to a given position.
                    if (params.mSpawnCount != 0) {
                        params.mSpawns[params.mSpawnCount - 1].mPosX = command->mArg1 << 9;
                        params.mSpawns[params.mSpawnCount - 1].mPosY = command->mArg2 << 9;
                        params.mSpawns[params.mSpawnCount - 1].mPosZ = -command->mArg3 << 9;
                    }
                } else if (command->mVariant == TRIAL_SPAWN_NOP) {
                } else if (command->mVariant == TRIAL_SPAWN_SPEED_UP) {
                    trial->mRemovedPerCut = command->mArg1;
                    trial->mIntervalCut = command->mArg2;
                    trial->mMinSpawnInterval = command->mArg3;
                    trial->mCapturedSinceCutCount = 0;
                } else if (command->mVariant == TRIAL_SPAWN_DELETE_TARGETS) {
                    if (command->mArg1 == 0) {
                        trial->mMap->DeleteAllTargets();
                    } else {
                        trial->mMap->DeleteTargetsOfSpecies(command->mArg1);
                    }
                } else if (command->mVariant == TRIAL_SPAWN_LIMIT) {
                    trial->mSpawnLimit = command->mArg1;
                }
                command++;
                break;
            case TRIAL_COMMAND_ARROW:
                // Show the arrow at a screen position, turned to point the way the command says.
                if (command->mVariant == TRIAL_ARROW_UP) {
                    Vec3 upPos = trial->mMap->mOrigin;
                    upPos.x += (command->mArg1 + 128) << 9;
                    upPos.z += (96 - command->mArg2) << 9;
                    SetBillboardPosition(trial->mArrow, upPos);
                    trial->mArrow.mAngle = 0;
                    trial->mArrow.mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                    RestartBillboardAnim(&trial->mArrow);
                    AdvanceBillboardAnim(&trial->mArrow);
                    trial->mArrow.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                    trial->mUnk_2d8 = 60;
                } else if (command->mVariant == TRIAL_ARROW_DOWN) {
                    Vec3 downPos = trial->mMap->mOrigin;
                    downPos.x += (command->mArg1 + 128) << 9;
                    downPos.z += (96 - command->mArg2) << 9;
                    SetBillboardPosition(trial->mArrow, downPos);
                    trial->mArrow.mAngle = -0x8000;
                    trial->mArrow.mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                    RestartBillboardAnim(&trial->mArrow);
                    AdvanceBillboardAnim(&trial->mArrow);
                    trial->mArrow.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                    trial->mUnk_2d8 = 60;
                } else if (command->mVariant == TRIAL_ARROW_RIGHT) {
                    Vec3 rightPos = trial->mMap->mOrigin;
                    rightPos.x += (command->mArg1 + 128) << 9;
                    rightPos.z += (96 - command->mArg2) << 9;
                    SetBillboardPosition(trial->mArrow, rightPos);
                    trial->mArrow.mAngle = 0x4000;
                    trial->mArrow.mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                    RestartBillboardAnim(&trial->mArrow);
                    AdvanceBillboardAnim(&trial->mArrow);
                    trial->mArrow.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                    trial->mUnk_2d8 = 60;
                } else if (command->mVariant == TRIAL_ARROW_LEFT) {
                    Vec3 leftPos = trial->mMap->mOrigin;
                    leftPos.x += (command->mArg1 + 128) << 9;
                    leftPos.z += (96 - command->mArg2) << 9;
                    SetBillboardPosition(trial->mArrow, leftPos);
                    trial->mArrow.mAngle = -0x4000;
                    trial->mArrow.mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                    RestartBillboardAnim(&trial->mArrow);
                    AdvanceBillboardAnim(&trial->mArrow);
                    trial->mArrow.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                    trial->mUnk_2d8 = 60;
                } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                    trial->mArrow.mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                }
                command++;
                break;
            case TRIAL_COMMAND_ESCAPE_ICON:
                if (command->mVariant == TRIAL_VARIANT_ON) {
                    trial->mMap->SetMapIcon18Allowed(TRUE);
                    trial->mMap->SetMapIcon18Locked(FALSE);
                } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                    trial->mMap->SetMapIcon18Allowed(FALSE);
                    trial->mMap->SetMapIcon18Locked(TRUE);
                }
                command++;
                break;
            case TRIAL_COMMAND_LINE_AND_PARTNER:
                if (command->mVariant == TRIAL_LINE_LENGTH_LIMIT) {
                    maxLineLength = command->mArg1;
                    if (maxLineLength == 0) {
                        maxLineLength = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[trial->mPlayerIndex]]
                                            .mLineLengthLimit;
                    }
                    trial->mMap->SetLineLengthLimit(maxLineLength);
                } else if (command->mVariant == TRIAL_LINE_NEED_ALL_ON) {
                    trial->mMap->SetLineNeedsAllAtOnce(TRUE);
                } else if (command->mVariant == TRIAL_LINE_NEED_ALL_OFF) {
                    trial->mMap->SetLineNeedsAllAtOnce(FALSE);
                } else if (command->mVariant == TRIAL_PARTNER_GAUGE_VALUE) {
                    SetMenuHpGaugePartnerValue(gMenuMgr, command->mArg1);
                    SetMenuHpGaugePartnerFraction(gMenuMgr, command->mArg2);
                } else if (command->mVariant == TRIAL_PARTNER_GAUGE_MAX) {
                    SetMenuHpGaugePartnerMax(gMenuMgr, command->mArg1);
                }
                command++;
                break;
            case TRIAL_COMMAND_TIME_PENALTY:
                if (command->mVariant == TRIAL_TIME_PENALTY_DISABLE) {
                    trial->mMap->SetTimePenaltyEnabled(FALSE);
                } else if (command->mVariant == TRIAL_TIME_PENALTY_ENABLE) {
                    trial->mMap->SetTimePenaltyEnabled(TRUE);
                }
                command++;
                break;
            case TRIAL_COMMAND_MAP_EVENT:
                // Commands that wait: ask the map to act, then come back to this command until it is done.
                if (command->mVariant == TRIAL_MAP_EVENT_SHAKE) {
                    if (trial->mMapActionRunning == 0) {
                        trial->mMap->RequestShakeEvent();
                        trial->mMapActionRunning = TRUE;
                        running = FALSE;
                    } else if (trial->mMap->IsShakeEventActive() != FALSE) {
                        trial->mCommandTimer = 1;
                        running = FALSE;
                    } else {
                        trial->mMapActionRunning = FALSE;
                        command++;
                    }
                } else if (command->mVariant == TRIAL_MAP_EVENT_LEVEL_UP ||
                           command->mVariant == TRIAL_MAP_EVENT_LEVEL_MAX) {
                    if (trial->mMapActionRunning == 0) {
                        if (command->mVariant == TRIAL_MAP_EVENT_LEVEL_UP) {
                            effect = 13;
                        } else if (command->mVariant == TRIAL_MAP_EVENT_LEVEL_MAX) {
                            effect = 14;
                        }
                        trial->mMap->RequestTelopEnd(effect);
                        trial->mMapActionRunning = TRUE;
                        running = FALSE;
                    } else if (trial->mMap->IsTelopEndActive() != FALSE) {
                        trial->mCommandTimer = 1;
                        running = FALSE;
                    } else {
                        trial->mMapActionRunning = FALSE;
                        command++;
                    }
                }
                break;
            default:
                running = FALSE;
                break;
        }
    }
    if (params.mSpawnCount != 0 || params.mSecondSpawnCount != 0) {
        trial->mMap->AddCaptureSpawns(&params);
        trial->mSpawnCount += params.mSpawnCount;
    }
    return command;
}

void SetupTrialMap(Trial *trial) {
    MapCreateParams params;
    TrialSpawnPick picks[32];
    TrialSpawnPick secondPicks[32];
    TrialCommand *command;
    Pokemon *character;
    TrialCommand *next;
    InputState *input;
    InputMgr *inputMgr;
    s32 lineParam;
    s32 i;
    s32 pickCount;
    s32 j;
    s32 k;
    u32 extraGroupId;
    InputState *otherInput;
    trial->mHasMap = TRUE;
    lineParam = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[trial->mPlayerIndex]].mLineLengthLimit;
    for (i = 0; i < 8; i++) {
        trial->mCharacters[i].mPinned = FALSE;
    }

    params.mMapId = MAP_CGRASS_DEFAULT;
    params.mUpdateMode = MAP_UPDATE_MODE_IN_VIEW;
    params.mReusesLoadedMap = 0;
    params.mIsFreeMode = 0;
    params.mUnk_0e = 0;
    params.mIsCompe = 0;
    params.mTime = 60;
    params.mPlayerIndex = trial->mPlayerIndex;
    params.mSpawnCount = 0;
    params.mSecondSpawnCount = 0;
    params.mTimeCountsUp = 0;
    params.mTimePenaltyEnabled = 0;
    params.mScoringEnabled = 0;
    params.mNeedsAllAtOnce = 0;
    params.mIcon18Allowed = 0;
    params.mIcon19Allowed = 0;
    params.mStartsGrayTinted = 0;
    params.mStartsDarkTinted = 0;
    params.mAddsTargetsToLineup = 0;
    params.mExperienceEnabled = 0;
    params.mEndCheckDisabled = 1;
    params.mCountsLoopStat = trial->mKeepsStats;
    params.mClearMessageId = 0;
    params.mIsReleaseMap = 0;
    if (trial->mTrialId == TRIAL_PARTNER_M || trial->mTrialId == TRIAL_PARTNER_P || trial->mTrialId == TRIAL_PARTNER) {
        params.mExperienceEnabled = 1;
    }
    SetMenuHpGaugeHp(gMenuMgr, gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[trial->mPlayerIndex]].mHp);
    SetMenuHpGaugeHpMax(gMenuMgr, gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[trial->mPlayerIndex]].mHp);
    SetMenuHpGaugePartnerValue(gMenuMgr, 0);
    SetMenuHpGaugePartnerFraction(gMenuMgr, 0);
    SetMenuHpGaugePartnerMax(gMenuMgr, 0);
    command = trial->mCommands;
    while (command->mKind != TRIAL_COMMAND_START) {
        // runs the set-up commands up to the start command, then creates the map
        switch (command->mKind) {
            case TRIAL_COMMAND_MAP:
                params.mMapId = command->mArg1;
                command++;
                break;

            case TRIAL_COMMAND_INPUT:
                if (command->mVariant == TRIAL_VARIANT_OFF) {
                    gInputMgr->mInput.mDisabled = TRUE;
                    gInputMgr->mCaptureLineInput.mDisabled = TRUE;
                } else if (command->mVariant == TRIAL_VARIANT_ON) {
                    inputMgr = gInputMgr;
                    input = &inputMgr->mInput;
                    input->mKeysDisabled = (inputMgr->mInput.mDisabled = 0);
                    inputMgr = gInputMgr;
                    otherInput = &inputMgr->mCaptureLineInput;
                    input = otherInput;
                    input->mKeysDisabled = (otherInput->mDisabled = 0);
                } else if (command->mVariant == TRIAL_INPUT_DISABLE_KEYS) {
                    gInputMgr->mInput.mKeysDisabled = TRUE;
                    gInputMgr->mCaptureLineInput.mKeysDisabled = TRUE;
                }
                command++;
                break;

            case TRIAL_COMMAND_SOUND:
                if (command->mVariant == TRIAL_SOUND_START_SEQ) {
                    trial->mSoundSeqId = command->mArg2;
                } else if (command->mVariant == TRIAL_SOUND_STOP_SEQ) {
                    trial->mSoundSeqId = SOUND_SEQ_ID(GROUP_BGMOFF, SEQ_BGMOFF);
                }
                command++;
                break;

            case TRIAL_COMMAND_TIMER:
                if (command->mVariant == TRIAL_VARIANT_ON) {
                    trial->mUseTimer = TRUE;
                    trial->mTimeCountsUp = FALSE;
                    params.mTime = command->mArg1 * 60;
                } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                    trial->mUseTimer = FALSE;
                    trial->mTimeCountsUp = FALSE;
                    params.mTime = 0x1734;
                } else if (command->mVariant == TRIAL_TIMER_COUNT_UP) {
                    trial->mUseTimer = TRUE;
                    trial->mTimeCountsUp = TRUE;
                    params.mTime = command->mArg1 * 60;
                    params.mTimeCountsUp = 1;
                }
                command++;
                break;

            case TRIAL_COMMAND_SCORE:
                if (command->mVariant == TRIAL_VARIANT_ON) {
                    params.mScoringEnabled = 1;
                } else {
                    params.mScoringEnabled = 0;
                }
                command++;
                break;

            case TRIAL_COMMAND_HP:
                if (command->mVariant == TRIAL_VARIANT_ON) {
                    trial->mUseHp = TRUE;
                    k = command->mArg1;
                    if (k <= 0) {
                        k = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[trial->mPlayerIndex]].mHpMax;
                    }
                    SetMenuHpGaugeHpNow(gMenuMgr, k, k);
                } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                    trial->mUseHp = FALSE;
                } else if (command->mVariant == TRIAL_HP_SET_MAX) {
                    k = command->mArg1;
                    if (k == 0) {
                        k = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mHpMax;
                    }
                    SetMenuHpGaugeHpMax(gMenuMgr, k);
                } else if (command->mVariant == TRIAL_HP_SET) {
                    k = command->mArg1;
                    if (k == 0) {
                        k = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mHp;
                    }
                    SetMenuHpGaugeHp(gMenuMgr, k);
                }
                command++;
                break;

            case TRIAL_COMMAND_PEN_ICON:
                if (command->mVariant == TRIAL_VARIANT_ON) {
                    params.mIcon19Allowed = 1;
                    trial->mIcon19Allowed = TRUE;
                } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                    params.mIcon19Allowed = 0;
                    trial->mIcon19Allowed = FALSE;
                }
                command++;
                break;

            case TRIAL_COMMAND_SPAWN:
                if (command->mVariant == TRIAL_SPAWN_NEAR_MIDDLE ||
                    command->mVariant == TRIAL_SPAWN_NEAR_MIDDLE_NO_REPEAT) {
                    pickCount = PickTrialSpawns(trial, command->mVariant, command->mArg1, picks, command->mArg3);
                    for (j = 0; j < pickCount; j++) {
                        if (params.mSpawnCount < 8) {
                            params.mSpawns[params.mSpawnCount].mSpecies = picks[j].mSpecies;
                            params.mSpawns[params.mSpawnCount].mScore = picks[j].mScore;
                            params.mSpawns[params.mSpawnCount].mTimeBonus = picks[j].mTimeBonusSeconds * 60;
                            params.mSpawns[params.mSpawnCount].mPokemonFlags = 0;
                            params.mSpawns[params.mSpawnCount].mPosX = RandomSigned(&trial->mRandom, 96) << 9;
                            params.mSpawns[params.mSpawnCount].mPosY = 0;
                            params.mSpawns[params.mSpawnCount].mPosZ = RandomSigned(&trial->mRandom, 64) << 9;
                            params.mSpawns[params.mSpawnCount].mHeading = RADIANS_HALF_TURN;
                            params.mSpawns[params.mSpawnCount].mStaysCounted = 0;
                            params.mSpawnCount++;
                        }
                    }

                } else if (command->mVariant == TRIAL_SPAWN_INTERVAL_GROUP) {
                    if (command->mArg2 > 0) {
                        trial->mSpawnGroup = gTrialData->mGroups + (command->mArg1 - FIRST_SPAWN_GROUP_ID);
                        trial->mSpawnTimer = 0;
                        trial->mSpawnInterval = command->mArg2;
                    } else {
                        trial->mSpawnGroup = NULL;
                    }
                } else if (command->mVariant == TRIAL_SPAWN_EXTRA_GROUP) {
                    if (command->mArg2 > 0) {
                        extraGroupId = command->mArg1;
                        trial->mExtraGroup = gTrialData->mGroups + (extraGroupId - FIRST_SPAWN_GROUP_ID);
                        trial->mExtraInterval = command->mArg2;
                        trial->mExtraRemaining = command->mArg3;
                    } else {
                        trial->mExtraGroup = NULL;
                    }
                } else if (command->mVariant == TRIAL_SPAWN_LINEUP) {
                    pickCount = PickTrialSpawns(trial, command->mVariant, command->mArg1, secondPicks, command->mArg3);
                    for (j = 0; j < pickCount; j++) {
                        if (params.mSpawnCount < 32) {
                            params.mSecondSpawns[params.mSecondSpawnCount].mSpecies = secondPicks[j].mSpecies;
                            params.mSecondSpawns[params.mSecondSpawnCount].mIsPartner =
                                (command->mArg1 == PARTNER_SPECIES_ID) ? (1) : (0);
                            params.mSecondSpawns[params.mSecondSpawnCount].mMemberIndex = -1;
                            params.mSecondSpawnCount++;
                        }
                    }

                } else if (command->mVariant == TRIAL_SPAWN_PLACE_LAST) {
                    if (params.mSpawnCount != 0) {
                        params.mSpawns[params.mSpawnCount - 1].mPosX = command->mArg1 << 9;
                        params.mSpawns[params.mSpawnCount - 1].mPosY = command->mArg2 << 9;
                        params.mSpawns[params.mSpawnCount - 1].mPosZ = -command->mArg3 << 9;
                    }
                } else if (command->mVariant == TRIAL_SPAWN_NOP) {
                } else if (command->mVariant == TRIAL_SPAWN_SPEED_UP) {
                    trial->mRemovedPerCut = command->mArg1;
                    trial->mIntervalCut = command->mArg2;
                    trial->mMinSpawnInterval = command->mArg3;
                    trial->mCapturedSinceCutCount = 0;
                } else if (command->mVariant == TRIAL_SPAWN_LIMIT) {
                    trial->mSpawnLimit = command->mArg1;
                }
                command++;
                break;

            case TRIAL_COMMAND_ESCAPE_ICON:
                if (command->mVariant == TRIAL_VARIANT_ON) {
                    params.mIcon18Allowed = 1;
                } else if (command->mVariant == TRIAL_VARIANT_OFF) {
                    params.mIcon18Allowed = 0;
                }
                command++;
                break;

            case TRIAL_COMMAND_LINE_AND_PARTNER:
                if (command->mVariant == TRIAL_LINE_LENGTH_LIMIT) {
                    if (command->mArg1 > 0) {
                        lineParam = command->mArg1;
                    }
                } else if (command->mVariant == TRIAL_LINE_NEED_ALL_ON) {
                    params.mNeedsAllAtOnce = 1;
                } else if (command->mVariant == TRIAL_LINE_NEED_ALL_OFF) {
                    params.mNeedsAllAtOnce = 0;
                } else if (command->mVariant == TRIAL_PARTNER_GAUGE_VALUE) {
                    SetMenuHpGaugePartnerValue(gMenuMgr, command->mArg1);
                    SetMenuHpGaugePartnerFraction(gMenuMgr, command->mArg2);
                } else if (command->mVariant == TRIAL_PARTNER_GAUGE_MAX) {
                    SetMenuHpGaugePartnerMax(gMenuMgr, command->mArg1);
                }
                command++;
                break;

            case TRIAL_COMMAND_TIME_PENALTY:
                if (command->mVariant == TRIAL_TIME_PENALTY_DISABLE) {
                    params.mTimePenaltyEnabled = 0;
                } else if (command->mArg1 == 52) {
                    params.mTimePenaltyEnabled = 1;
                }
                command++;
                break;

            case TRIAL_COMMAND_FIRST_CHARACTER:

            case TRIAL_COMMAND_SECOND_CHARACTER:
                i = command->mKind - 22;
                if (command->mVariant == TRIAL_CHARACTER_PIN) {
                    trial->mCharacters[i - 1].mPinned = TRUE;
                }
                command++;
                break;

            default:
                next = ExecTrialCommand(trial, command);
                if (command != next) {
                    command = next;
                } else {
                    next = ExecTrialMapCommands(trial, command);
                    if (command != next) {
                        command = next;
                    } else {
                        command++;
                    }
                }
                break;
        }
    }

    trial->mNextCommand = command;
    if (trial->mStartHp != -1) {
        SetMenuHpGaugeHp(gMenuMgr, trial->mStartHp);
    }
    if (trial->mStartTime != -1) {
        params.mTime = trial->mStartTime;
    }
    trial->mMap = LoadCaptureMap(gMapMgr, &params);
    trial->mMap->SetLineLengthLimit(lineParam);
    trial->mCharacterCount = params.mSpawnCount;
    j = 0;
    character = trial->mMap->GetPokemonList()->mFirst;
    while (character != NULL) {
        k = trial->mCharacterCount - j - 1;
        SetCharacterHandle(&trial->mCharacters[k].mRef, character);
        trial->mCharacters[k].mLeaving = FALSE;
        if (trial->mCharacters[k].mPinned != 0) {
            SetWaitControl(gCharacterMgr, character);
            trial->mCharacters[k].mPinX = character->GetPosition()->x;
            trial->mCharacters[k].mPinZ = character->GetPosition()->z;
        }
        j++;
        character = character->mNext;
    }

    trial->mUnk_2f5 = TRUE;
}

void StartTrial(Trial *trial) {
    TrialCommand *command = trial->mCommands;
    while (command->mKind != TRIAL_COMMAND_ACTION) {
        if (command->mKind == TRIAL_COMMAND_MAP) {
            break;
        }
        command++;
    }
    if (command->mVariant == TRIAL_MAP_FIELD) {
        if (gModeMgr->IsSoundGroupLoadedBelowKind3(GROUP_FIELD_FGM) == FALSE) {
            gModeMgr->UnloadSoundGroupsFromKind1();
            gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
        }
        SkipTrialMapSetup(trial);
    } else if (command->mVariant == TRIAL_MAP_CAPTURE) {
        if (gModeMgr->IsSoundGroupLoadedBelowKind3(GROUP_CAPTURE_FGM) == FALSE) {
            gModeMgr->UnloadSoundGroupsFromKind1();
            gModeMgr->LoadKind1SoundGroup(GROUP_CAPTURE_FGM);
        }
        SetupTrialMap(trial);
    }
}

void ResetTrial(Trial *trial) {
    if (trial->mMap != NULL) {
        ReleaseLoadedMap(gMapMgr, trial->mMap);
        trial->mMap = NULL;
    }
    trial->mNextCommand = trial->mCommands;
    trial->mUseTimer = FALSE;
    trial->mTimeCountsUp = FALSE;
    trial->mUseHp = FALSE;
    trial->mIcon19Allowed = FALSE;
    trial->mSucceeded = FALSE;
    trial->mFailed = FALSE;
    trial->mEndRequested = FALSE;
    trial->mStartPending = FALSE;
    trial->mStartEffectArg = 0;
    trial->mStartTimer = 0;
    trial->mHoldTimer = 0;
    trial->mHeld = FALSE;
    trial->mCommandTimer = 0;
}

s32 PickGroupEntries(Trial *trial, TrialGroup *group, TrialSpawnPick *picks, s32 count) {
    u8 taken[32];
    s32 i;
    s32 j;
    s32 roll;
    s32 pickIndex;
    s32 weightLeft;
    if (count >= group->mEntryCount) {
        // when every entry is asked for, take them all and draw the rest
        for (i = 0; i < group->mEntryCount; i++) {
            picks[i].mSpecies = group->mEntries[i].mSpecies;
            picks[i].mScore = group->mEntries[i].mScore;
            picks[i].mTimeBonusSeconds = group->mEntries[i].mTimeBonusSeconds;
        }
        PickGroupEntries(trial, group, picks + group->mEntryCount, count - group->mEntryCount);
    } else {
        for (i = 0; i < 32; i++) {
            taken[i] = 0;
        }
        weightLeft = group->mTotalWeight;
        for (pickIndex = 0; pickIndex < count; pickIndex++) {
            TrialGroupEntry *entries;
            roll = RandomBelow(&trial->mRandom, weightLeft);
            entries = group->mEntries;
            for (j = 0; roll > 0; j++) {
                if (taken[j] == 0) {
                    roll -= entries[j].mWeight;
                    if (roll <= 0) {
                        break;
                    }
                }
            }
            picks[pickIndex].mSpecies = entries[j].mSpecies;
            picks[pickIndex].mScore = entries[j].mScore;
            picks[pickIndex].mTimeBonusSeconds = entries[j].mTimeBonusSeconds;
            taken[j] = TRUE;
            weightLeft -= entries[j].mWeight;
        }
    }
    return count;
}

// Picks entries of a group by weight, without a repeat until another group is asked for.
s32 PickUnusedGroupEntries(Trial *trial, TrialGroup *group, TrialSpawnPick *picks, s32 count) {
    s32 unused[16];
    TrialGroupEntry *entries;
    s32 countOrRoll;
    s32 i;
    s32 j;
    s32 weightSum;
    s32 entryCount;
    s32 flagIndex;
    if (trial->mLastPickGroup != group) {
        trial->mLastPickGroup = group;
        for (flagIndex = 0; flagIndex < 16; flagIndex++) {
            trial->mUsedEntries[flagIndex] = FALSE;
        }
    }
    entries = group->mEntries;
    countOrRoll = 0;
    weightSum = 0;
    i = 0;
    entryCount = group->mEntryCount;
    for (; i < entryCount; i++) {
        if (trial->mUsedEntries[i] == 0) {
            unused[countOrRoll] = i;
            weightSum += entries[i].mWeight;
            countOrRoll++;
        }
    }

    if (count > countOrRoll) {
        count = countOrRoll;
    }
    // When the whole group is asked for, all its entries are simply taken.
    if (count >= entryCount) {
        count = 0;
        for (j = 0; j < group->mEntryCount; j++) {
            if (trial->mUsedEntries[unused[j]] == 0) {
                trial->mUsedEntries[unused[j]] = TRUE;
                picks[count].mSpecies = entries[j].mSpecies;
                picks[count].mScore = entries[j].mScore;
                picks[count].mTimeBonusSeconds = entries[j].mTimeBonusSeconds;
                count++;
            }
        }

    } else {
        for (i = 0; i < count; i++) {
            TrialGroupEntry *entry;
            countOrRoll = RandomBelow(&trial->mRandom, weightSum);
            for (j = 0; countOrRoll > 0; j++) {
                countOrRoll -= entries[unused[j]].mWeight;
                if (countOrRoll <= 0) {
                    break;
                }
            }

            entryCount = unused[j];
            entry = &entries[entryCount];
            picks[i].mSpecies = entry->mSpecies;
            picks[i].mScore = entry->mScore;
            picks[i].mTimeBonusSeconds = entry->mTimeBonusSeconds;
            weightSum -= entry->mWeight;
            trial->mUsedEntries[entryCount] = TRUE;
        }
    }
    return count;
}

s32 PickTrialSpawns(Trial *trial, u16 variant, s32 spawnId, TrialSpawnPick *picks, s32 count) {
    s32 i;
    if (count > 32) {
        count = 32;
    }
    // 236 is the partner's species, other ids below 1000 are one species, from 1000 on a weighted group
    if (spawnId == 236) {
        for (i = 0; i < count; i++) {
            picks[i].mSpecies =
                GetPartnerSpecies(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[trial->mPlayerIndex]);
            picks[i].mScore = 0;
            picks[i].mTimeBonusSeconds = 0;
        }
    } else if (spawnId < FIRST_SPAWN_GROUP_ID) {
        for (i = 0; i < count; i++) {
            picks[i].mSpecies = spawnId;
            picks[i].mScore = 0;
            picks[i].mTimeBonusSeconds = 0;
        }
    } else if (variant == TRIAL_SPAWN_NEAR_MIDDLE_NO_REPEAT) {
        PickUnusedGroupEntries(trial, gTrialData->mGroups + (spawnId - FIRST_SPAWN_GROUP_ID), picks, count);
    } else {
        PickGroupEntries(trial, gTrialData->mGroups + (spawnId - FIRST_SPAWN_GROUP_ID), picks, count);
    }
    return count;
}

// Keeps adding Pokemon to the trial's map at an interval, up to its limit of targets.
void UpdateTrialSpawns(Trial *trial) {
    TrialSpawnPick pick;
    MapCreateParams params;
    s32 number;
    s32 unused;
    if (trial->mSpawnGroup == NULL) {
        return;
    }
    if (trial->mMap->IsTimerRunning() == FALSE) {
        return;
    }
    number = trial->mMap->CountTargets();
    if (number == 0) {
        trial->mSpawnTimer = 0;
    }
    if (number < trial->mSpawnLimit) {
        if (trial->mSpawnTimer != 0) {
            trial->mSpawnTimer--;
        } else {
            TrialGroup *extraGroup;
            trial->mSpawnTimer = trial->mSpawnInterval;
            extraGroup = trial->mExtraGroup;
            // Every so many spawns one comes from the extra group instead.
            if (extraGroup != NULL && trial->mExtraRemaining != 0 &&
                (trial->mSpawnCount + 1) % trial->mExtraInterval == 0) {
                number = PickGroupEntries(trial, extraGroup, &pick, 1);
                if (number > 0) {
                    trial->mExtraRemaining--;
                }
            } else {
                number = PickGroupEntries(trial, trial->mSpawnGroup, &pick, 1);
            }
            if (number > 0) {
                params.mSpawnCount = 0;
                params.mSecondSpawnCount = 0;
                params.mStartsDarkTinted = 0;
                params.mStartsGrayTinted = 0;
                params.mAddsTargetsToLineup = 0;
                params.mExperienceEnabled = 0;
                params.mSpawns[params.mSpawnCount].mSpecies = pick.mSpecies;
                params.mSpawns[params.mSpawnCount].mScore = pick.mScore;
                params.mSpawns[params.mSpawnCount].mTimeBonus = pick.mTimeBonusSeconds * 60;
                params.mSpawns[params.mSpawnCount].mPokemonFlags = 0;
                params.mSpawns[params.mSpawnCount].mPosX = RandomSigned(&trial->mRandom, 96) << 9;
                params.mSpawns[params.mSpawnCount].mPosY = 0;
                params.mSpawns[params.mSpawnCount].mPosZ = RandomSigned(&trial->mRandom, 64) << 9;
                params.mSpawns[params.mSpawnCount].mHeading = RADIANS_HALF_TURN;
                params.mSpawnCount++;
                trial->mMap->AddCaptureSpawns(&params);
                trial->mSpawnCount += params.mSpawnCount;
            }
        }
    }
    // Each batch of captures shortens the interval, down to a minimum.
    if (trial->mRemovedPerCut != 0) {
        if (trial->mCapturedSinceCutCount >= trial->mRemovedPerCut) {
            trial->mCapturedSinceCutCount -= trial->mRemovedPerCut;
            trial->mSpawnInterval -= trial->mIntervalCut;
            if (trial->mSpawnInterval < trial->mMinSpawnInterval) {
                trial->mSpawnInterval = trial->mMinSpawnInterval;
            }
        }
    }
}

// A condition whose command is already in use is not added again; a full list drops a new one.
void AddTrialCondition(Trial *trial, u16 kind, u16 variant, s32 arg1, s32 arg2, s32 arg3) {
    TrialCondition condition;
    s32 i;
    condition.mAction = 0;
    condition.mCommand.mKind = kind;
    condition.mCommand.mVariant = variant;
    condition.mCommand.mArg1 = arg1;
    condition.mCommand.mArg2 = arg2;
    condition.mCommand.mArg3 = arg3;
    u16 newKind = condition.mCommand.mKind;
    u16 newVariant = condition.mCommand.mVariant;
    for (i = 0; i < 16; i++) {
        if (trial->mConditions[i].mUsed == 1 && newKind == trial->mConditions[i].mCommand.mKind &&
            newVariant == trial->mConditions[i].mCommand.mVariant &&
            condition.mCommand.mArg1 == trial->mConditions[i].mCommand.mArg1 &&
            condition.mCommand.mArg2 == trial->mConditions[i].mCommand.mArg2 &&
            condition.mCommand.mArg3 == trial->mConditions[i].mCommand.mArg3) {
            return;
        }
    }
    for (i = 0; i < 16; i++) {
        if (trial->mConditions[i].mUsed == 0) {
            trial->mConditions[i].mUsed = TRUE;
            trial->mConditions[i].mMet = FALSE;
            trial->mConditions[i].mAction = condition.mAction;
            *(TrialCommandView *) &trial->mConditions[i].mCommand = *(TrialCommandView *) &condition.mCommand;
            return;
        }
    }
}

static inline PokemonDataEntry *GetTrialPokemonDataEntry(EnumInt index) {
    return &gPokemonDataTable->mEntries[index];
}

// Marks the conditions met this call and gives each its action; TRUE when there is any.
BOOL UpdateTrialConditions(Trial *trial) {
    s32 newlyMet = FALSE;
    TrialCondition *condition = trial->mConditions;
    s32 i;
    for (i = 0; i < 16; condition++, i++) {
        s32 negated;
        s32 speciesNo;
        s32 indexOrYakumonoId;
        s32 count;
        s32 otherSpeciesNo;
        s32 removedCount;
        s32 removedSpeciesNo;
        s32 activeCount;
        s32 met;
        Pokemon *character;
        Yakumono *yakumono;
        if (condition->mUsed == 0 || condition->mMet != 0) {
            continue;
        }
        // kind 8 conditions are met when the test fails; the time and HP tests then compare with <=
        negated = condition->mCommand.mKind == TRIAL_COMMAND_CONDITION_NOT ? 1 : 0;
        switch (condition->mCommand.mVariant - TRIAL_CONDITION_FIRST) {
            case TRIAL_CONDITION_SPECIES_CAPTURED:
                for (speciesNo = GetTrialPokemonDataEntry((EnumInt) condition->mCommand.mArg1)->mRecord->mSpeciesNo,
                    indexOrYakumonoId = 0;
                     indexOrYakumonoId < 32; indexOrYakumonoId++) {
                    if (speciesNo == trial->mRemovedRecords[indexOrYakumonoId].mSpeciesNo &&
                        (negated ^ trial->mRemovedRecords[indexOrYakumonoId].mCaptured) != 0) {
                        newlyMet = TRUE;
                        condition->mMet = TRUE;
                        condition->mAction = condition->mCommand.mArg2;
                        break;
                    }
                }
                break;
            case TRIAL_CONDITION_SPECIES_CAPTURING:
                otherSpeciesNo =
                    gPokemonDataTable->mEntries[GetSpeciesOrPartnerSpecies(trial, condition->mCommand.mArg1)]
                        .mRecord->mSpeciesNo;
                character = trial->mMap->GetPokemonList()->mFirst;
                for (; character != NULL; character = character->mNext) {
                    if (character->mKind != POKEMON_KIND_ASSIST && otherSpeciesNo == character->GetNoInKind()) {
                        met = (character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) == 0 &&
                                      character->mCaptureStarted != 0
                                  ? 1
                                  : 0;
                        if ((negated ^ met) != 0) {
                            newlyMet = TRUE;
                            condition->mMet = TRUE;
                            condition->mAction = condition->mCommand.mArg2;
                            break;
                        }
                    }
                }
                break;
            case TRIAL_CONDITION_CAPTURE_COUNT:
                met = trial->mTrialCaptureCount >= condition->mCommand.mArg1 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_CAPTURING_COUNT:
                count = 0;
                character = trial->mMap->GetPokemonList()->mFirst;
                for (; character != NULL; character = character->mNext) {
                    if (character->mKind != POKEMON_KIND_ASSIST && character->mCaptureStarted != 0) {
                        count++;
                    }
                }
                met = count >= condition->mCommand.mArg1 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_SPECIES_CAPTURE_COUNT:
                removedCount = 0;
                removedSpeciesNo = GetTrialPokemonDataEntry((EnumInt) condition->mCommand.mArg1)->mRecord->mSpeciesNo;
                for (indexOrYakumonoId = 0; indexOrYakumonoId < 32; indexOrYakumonoId++) {
                    if (removedSpeciesNo == trial->mRemovedRecords[indexOrYakumonoId].mSpeciesNo &&
                        trial->mRemovedRecords[indexOrYakumonoId].mCaptured != 0) {
                        removedCount++;
                    }
                }
                met = removedCount >= condition->mCommand.mArg2 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg3;
                }
                break;
            case TRIAL_CONDITION_IN_PLAY_COUNT:
                count = 0;
                character = trial->mMap->GetPokemonList()->mFirst;
                for (; character != NULL; character = character->mNext) {
                    if (character->mKind != POKEMON_KIND_ASSIST &&
                        (character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                        count++;
                    }
                }
                met = count >= condition->mCommand.mArg1 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_SPECIES_IN_PLAY_COUNT:
                activeCount = 0;
                speciesNo = gPokemonDataTable->mEntries[GetSpeciesOrPartnerSpecies(trial, condition->mCommand.mArg1)]
                                .mRecord->mSpeciesNo;
                character = trial->mMap->GetPokemonList()->mFirst;
                for (; character != NULL; character = character->mNext) {
                    if (character->mKind != POKEMON_KIND_ASSIST &&
                        (character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
                        speciesNo == character->GetNoInKind()) {
                        activeCount++;
                    }
                }
                met = activeCount >= condition->mCommand.mArg2 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg3;
                }
                break;
            case TRIAL_CONDITION_YAKUMONO_COUNT:
                count = 0;
                for (yakumono = trial->mMap->mYakumonoList.mHead; yakumono != NULL; yakumono = yakumono->mNext) {
                    count++;
                }
                met = count >= condition->mCommand.mArg1 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_YAKUMONO_ID_COUNT:
                count = 0;
                for (yakumono = trial->mMap->mYakumonoList.mHead; yakumono != NULL; yakumono = yakumono->mNext) {
                    indexOrYakumonoId = yakumono->GetCharacterId();
                    if (indexOrYakumonoId == GetSpeciesOrPartnerSpecies(trial, condition->mCommand.mArg1)) {
                        count++;
                    }
                }
                met = count >= condition->mCommand.mArg2 ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg2;
                }
                break;
            case TRIAL_CONDITION_TIME:
                if (trial->mMap->CountPendingScores() == 0) {
                    if (negated == 0) {
                        if (GetTrialTime(trial) >= condition->mCommand.mArg1 * 60) {
                            newlyMet = TRUE;
                            condition->mMet = TRUE;
                            condition->mAction = condition->mCommand.mArg2;
                        }
                    } else {
                        if (GetTrialTime(trial) <= condition->mCommand.mArg1 * 60) {
                            newlyMet = TRUE;
                            condition->mMet = TRUE;
                            condition->mAction = condition->mCommand.mArg2;
                        }
                    }
                }
                break;
            case TRIAL_CONDITION_HP:
                count = trial->mPendingHp + gMenuMgr->mHp;
                if (negated == 0) {
                    if (count >= condition->mCommand.mArg1) {
                        newlyMet = TRUE;
                        condition->mMet = TRUE;
                        condition->mAction = condition->mCommand.mArg2;
                    }
                } else {
                    if (count <= condition->mCommand.mArg1) {
                        newlyMet = TRUE;
                        condition->mMet = TRUE;
                        condition->mAction = condition->mCommand.mArg2;
                    }
                }
                break;
            case TRIAL_CONDITION_DEMO_PEN_FINISHED:
                met = IsDemoPenFinished(gInputMgr);
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg1;
                }
                break;
            case TRIAL_CONDITION_MESSAGE_CLOSED:
                met = IsMessageWindowBusy(6) == FALSE ? 1 : 0;
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg1;
                }
                break;
            case TRIAL_CONDITION_NONE_LEAVING:
                met = IsNoCharacterLeaving(trial, trial->mMap);
                if ((negated ^ met) != 0) {
                    newlyMet = TRUE;
                    condition->mMet = TRUE;
                    condition->mAction = condition->mCommand.mArg1;
                }
                break;
        }
    }
    return newlyMet;
}

// Of the met actions fail wins, then success, end, skip; skip jumps to a command of kind 9 or 6.
BOOL ApplyTrialConditions(Trial *trial) {
    // one flag per met condition action: success, failure, skip, end
    s32 succeed = FALSE;
    s32 fail = FALSE;
    s32 skip = FALSE;
    s32 end = FALSE;
    TrialCondition *condition;
    s32 i;
    for (condition = trial->mConditions, i = 0; i < 16; condition++, i++) {
        if (condition->mUsed != 0 && condition->mMet != 0) {
            s32 action = condition->mAction;
            if (action == ACTION_SUCCEED) {
                succeed = TRUE;
            } else if (action == ACTION_FAIL) {
                fail = TRUE;
            } else if (action == ACTION_SKIP) {
                skip = TRUE;
            } else if (action == ACTION_END) {
                end = TRUE;
            }
        }
    }
    if (fail != 0) {
        trial->mFailed = TRUE;
        return TRUE;
    }
    if (succeed != 0) {
        trial->mSucceeded = TRUE;
        return TRUE;
    }
    if (end != 0) {
        trial->mEndRequested = TRUE;
        return TRUE;
    }
    if (skip != 0) {
        while (trial->mNextCommand->mKind != TRIAL_COMMAND_SKIP_END &&
               trial->mNextCommand->mKind != TRIAL_COMMAND_ACTION) {
            trial->mNextCommand++;
        }
        if (trial->mNextCommand->mKind == TRIAL_COMMAND_SKIP_END) {
            if (trial->mNextCommand->mVariant == TRIAL_SKIP_END_CLEAR_CONDITIONS) {
                s32 j;
                TrialCondition *slot;
                for (slot = trial->mConditions, j = 0; j < 16; slot++, j++) {
                    if (slot->mUsed != 0) {
                        slot->mUsed = FALSE;
                    }
                }
            } else if (trial->mNextCommand->mVariant == TRIAL_SKIP_END_CLEAR_MET) {
                s32 j;
                TrialCondition *slot;
                for (slot = trial->mConditions, j = 0; j < 16; slot++, j++) {
                    if (slot->mUsed != 0 && slot->mMet != 0) {
                        slot->mUsed = FALSE;
                    }
                }
            }
            trial->mNextCommand++;
            trial->mCommandTimer = 0;
        }
        return FALSE;
    }
    return FALSE;
}

void UpdateTrialCommands(Trial *trial) {
    TrialCommand *next;
    if (trial->mCommandTimer != 0) {
        trial->mCommandTimer--;
    } else {
        while (trial->mCommandTimer == 0) {
            next = ExecTrialCommand(trial, trial->mNextCommand);
            if (trial->mNextCommand == next) {
                next = ExecTrialMapCommands(trial, trial->mNextCommand);
            }
            if (trial->mNextCommand == next) {
                return;
            }
            trial->mNextCommand = next;
        }
    }
}

// Which special condition has been met, 0 for none.
s32 GetMetConditionKind(Trial *trial) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (trial->mConditions[i].mUsed != 0 && trial->mConditions[i].mMet != 0) {
            u16 variant = trial->mConditions[i].mCommand.mVariant;
            if (variant == (TRIAL_CONDITION_FIRST + TRIAL_CONDITION_TIME)) {
                return MET_TIME;
            }
            if (variant == (TRIAL_CONDITION_FIRST + TRIAL_CONDITION_HP)) {
                return MET_HP;
            }
            if (variant == (TRIAL_CONDITION_FIRST + TRIAL_CONDITION_SPECIES_CAPTURED)) {
                return MET_REMOVED;
            }
        }
    }
    return 0;
}

BOOL IsTrialQuitAllowed(Trial *trial) {
    if (trial->mKeepsBestResults == 0) {
        return FALSE;
    }
    if (trial->mMap == NULL) {
        return FALSE;
    }
    if (trial->mMap->IsCapturePlaying() == FALSE) {
        return FALSE;
    }
    if (trial->mMapActionRunning != 0) {
        return FALSE;
    }
    if (trial->mEnding != 0) {
        return FALSE;
    }
    if (trial->mStartEffect == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL CanOpenQuitPrompt(Trial *trial) {
    if (IsTrialQuitAllowed(trial) == FALSE) {
        return FALSE;
    }
    if (trial->mQuitState == QUIT_STATE_NONE) {
        return TRUE;
    }
    return FALSE;
}

// Plays the start effect if one is set; returns TRUE while it is running.
BOOL UpdateTrialStart(Trial *trial) {
    s32 started = FALSE;
    if (trial->mStartPending != 0) {
        if (trial->mStartEffect != 0) {
            ReleaseMenuHpGauge(gMenuMgr);
            trial->mMap->SetMapIcon19Locked(TRUE);
            trial->mMap->SetMapIcon18Locked(TRUE);
            gModeMgr->StartScreenTelop(trial->mStartEffect, trial->mStartEffectArg);
            trial->mStartEffectRunning = TRUE;
            trial->mStartTimer = 10;
        } else {
            trial->mStartEffectRunning = started;
            started = TRUE;
        }
        trial->mStartPending = FALSE;
    }
    if (trial->mStartEffectRunning == TRUE) {
        if (gModeMgr->IsScreenTelopDone() == FALSE) {
            if (trial->mStartTimer != 0) {
                trial->mStartTimer--;
            } else {
                gModeMgr->StartScreenTelop(0, 0);
                trial->mStartEffect = 0;
                trial->mStartEffectRunning = FALSE;
                started = TRUE;
            }
        }
    }
    if (started != 0 && trial->mHasMap != 0) {
        if (trial->mUseTimer != 0) {
            trial->mMap->SetTimerEnabled(TRUE);
        }
        if (trial->mStarted == 0) {
            if (trial->mUseHp != 0) {
                ShowMenuHpGauge(gMenuMgr);
            }
            gModeMgr->SetupCaptureMenuButtons(trial->mPlayerIndex);
            trial->mStarted = TRUE;
        }
        trial->mMap->StartCapture();
    }
    if (trial->mStartEffectRunning != 0 || trial->mStartTimer != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsTrialTimed(Trial *trial) {
    return trial->mUseTimer;
}

s32 GetTrialTime(Trial *trial) {
    if (IsTrialTimed(trial) == FALSE) {
        return 0;
    }
    if (trial->mHasMap != 0) {
        return trial->mMap->GetClockFrames();
    }
    return 0;
}

s32 PickTrialPokemon(Trial *trial, Pokemon *pokemon) {
    return trial->mMap->PickPokemon(pokemon);
}

void RequestTrialLineupToggle(Trial *trial) {
    trial->mMap->RequestLineupToggle();
}

void StartTrialSuccess(Trial *trial) {
    trial->mEnding = TRUE;
    trial->mEndEffectTimer = 0x78;
    trial->mEndTimer = 0x78;
    if (trial->mUseEndEffect != 0) {
        if (GetMetConditionKind(trial) == MET_TIME) {
            trial->mEndEffect = 5;
        } else {
            trial->mEndEffect = 12;
            gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_CAPTURE_BGM, SEQ_FANFARE01), 0);
        }
    } else {
        trial->mEndEffectTimer = 30;
        trial->mEndTimer = 30;
    }
    trial->mMap->RemoveMapLineCharacters();
    gInputMgr->mInput.mKeysDisabled = 1;
    gInputMgr->mCaptureLineInput.mKeysDisabled = 1;
}

void StartTrialFailure(Trial *trial) {
    trial->mEnding = TRUE;
    trial->mEndEffectTimer = 0x78;
    trial->mEndTimer = 0x78;
    if (trial->mUseEndEffect != 0) {
        if (GetMetConditionKind(trial) == MET_TIME) {
            trial->mEndEffect = 10;
        } else {
            trial->mEndEffect = 11;
        }
    } else {
        trial->mEndEffectTimer = 30;
        trial->mEndTimer = 30;
    }
    if (GetMetConditionKind(trial) == MET_HP) {
        trial->mMap->StartSlowMotion();
    }
}

s32 UpdateTrialEnd(Trial *trial) {
    if (trial->mEndEffectTimer > 0) {
        trial->mEndEffectTimer--;
        if (trial->mEndEffectTimer == 0 && trial->mUseEndEffect != 0) {
            gModeMgr->StartScreenTelop(trial->mEndEffect, 0);
        }
    } else if (trial->mEndTimer > 0) {
        trial->mEndTimer--;
    } else if (trial->mEndDone == 0) {
        if (gModeMgr->IsScreenTelopDone() == FALSE) {
            trial->mEndDone = TRUE;
        }
    }
    return 0;
}

// Asks whether to quit; returns 1 to block commands, conditions and spawns, 2 to hold spawns and the frame count.
u8 UpdateQuitPrompt(Trial *trial) {
    u8 result = 0;
    switch (trial->mQuitState) {
        case QUIT_STATE_NONE:
            return result;
        case QUIT_STATE_REQUESTED:
            if (IsTrialQuitAllowed(trial) == FALSE) {
                result = 0;
                trial->mQuitState = QUIT_STATE_NONE;
                break;
            }
            trial->mMap->RemoveMapLineCharacters();
            result = QUIT_PROMPT_OPENING;
            gInputMgr->mCaptureLineInput.mKeysDisabled = TRUE;
            trial->mQuitStateFrames = 0;
            trial->mQuitState = QUIT_STATE_OPENING;
            break;
        case QUIT_STATE_OPENING:
            if (IsTrialQuitAllowed(trial) == FALSE) {
                InputMgr *input = gInputMgr;
                InputState *state = &input->mCaptureLineInput;
                result = 0;
                state->mDisabled = result;
                state->mKeysDisabled = state->mDisabled;
                trial->mQuitState = result;
                break;
            }
            if (trial->mQuitStateFrames++ > 10) {
                MessageWindow *window = ShowMessageWithArgs(3, 0xda0015, 0, 0, 0, 0);
                window->mKeyWaitFgmNumber = 0;
                window->mEndFgmNumber = 0;
                RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 0x80, 0x60, 0);
                gModeMgr->SetVolumeLimit(30);
                trial->mQuitState = QUIT_STATE_ASKING;
                result = QUIT_PROMPT_ASKED;
            } else {
                result = QUIT_PROMPT_OPENING;
            }
            break;
        case QUIT_STATE_ASKING:
            if (IsTrialQuitAllowed(trial) == FALSE) {
                InputState *state;
                InputMgr *input;
                CloseMessageWindow(3);
                if (gMenuMgr->mMenu != NULL) {
                    gMenuMgr->mMenu->CloseMenuIconSet(15);
                }
                gModeMgr->SetVolumeLimit(127);
                input = gInputMgr;
                state = &input->mCaptureLineInput;
                result = 0;
                state->mDisabled = result;
                state->mKeysDisabled = state->mDisabled;
                trial->mQuitState = result;
                break;
            } else {
                s32 choice;
                if (gMenuMgr->mMenu != NULL) {
                    choice = gMenuMgr->mMenu->GetMenuChoice();
                } else {
                    choice = -1;
                }
                if (choice == 0) {
                    CloseMessageWindow(3);
                    trial->mQuitStateFrames = 0;
                    trial->mQuitState = QUIT_STATE_QUIT_WAIT;
                } else if (choice == 1) {
                    CloseMessageWindow(3);
                    trial->mQuitStateFrames = 0;
                    trial->mQuitState = QUIT_STATE_RESUME_WAIT;
                }
                result = QUIT_PROMPT_ASKED;
            }
            break;
        case QUIT_STATE_QUIT_WAIT:
            if (trial->mQuitStateFrames++ > 60) {
                trial->mQuitState = QUIT_STATE_QUIT;
            }
            result = QUIT_PROMPT_ASKED;
            break;
        case QUIT_STATE_QUIT: {
            InputMgr *input = gInputMgr;
            InputState *state = &input->mCaptureLineInput;
            state->mDisabled = result;
            state->mKeysDisabled = state->mDisabled;
            trial->mEndRequested = TRUE;
            result = QUIT_PROMPT_ASKED;
            break;
        }
        case QUIT_STATE_RESUME_WAIT:
            if (trial->mQuitStateFrames++ > 60) {
                InputState *state;
                InputMgr *input;
                gModeMgr->SetVolumeLimit(127);
                input = gInputMgr;
                state = &input->mCaptureLineInput;
                state->mDisabled = FALSE;
                state->mKeysDisabled = state->mDisabled;
                trial->mQuitState = QUIT_STATE_NONE;
            }
            result = QUIT_PROMPT_ASKED;
            break;
    }
    return result;
}

// Runs a trial for a frame and returns whether it plays, waits, is held or has ended.
s32 UpdateTrial(Trial *trial) {
    s32 busy = FALSE;
    s32 held = FALSE;
    s32 prompting = FALSE;
    s32 promptResult = UpdateQuitPrompt(trial);
    if (promptResult == QUIT_PROMPT_OPENING) {
        prompting = TRUE;
    } else if (promptResult == QUIT_PROMPT_ASKED) {
        held = TRUE;
    }
    RemoveDepartedCharacters(trial);
    if (trial->mSucceeded == 0 && trial->mFailed == 0 && trial->mEndRequested == 0 && prompting == 0) {
        UpdateTrialCommands(trial);
    }
    if (prompting == 0) {
        if (UpdateTrialConditions(trial) != FALSE && ApplyTrialConditions(trial) != FALSE && trial->mHasMap != 0) {
            trial->mMap->StopCapture();
        }
        if (trial->mEndDone == 0 && trial->mEnding == 0) {
            if (trial->mSucceeded != 0) {
                StartTrialSuccess(trial);
            } else if (trial->mFailed != 0) {
                StartTrialFailure(trial);
            }
        }
        if (trial->mEnding != 0) {
            UpdateTrialEnd(trial);
        }
        if (UpdateTrialStart(trial) != FALSE) {
            busy = TRUE;
        }
    }
    if (trial->mUseHp == 0) {
        SetMenuHpGaugeHp(gMenuMgr, 10);
        SetMenuHpGaugeHpMax(gMenuMgr, 10);
        ShowMenuHpGauge(gMenuMgr);
    }
    if (IsMessageWindowClosed(6) == FALSE) {
        busy = TRUE;
    }
    if (trial->mHeld != 0) {
        held = TRUE;
    }
    if (trial->mHoldTimer != 0) {
        trial->mHoldTimer--;
        held = TRUE;
    }
    if (held == 0 && prompting == 0) {
        UpdateTrialSpawns(trial);
    }
    if (held == 0) {
        trial->mPlayFrames++;
    }
    RemoveInactiveCharacters(trial);
    UpdateHpRecovery(trial);
    if (trial->mUseDemoPen != 0) {
        InputMgr *input = gInputMgr;
        input->mDemoPenPaused = (held != 0 || busy != 0) ? 1 : 0;
    }
    AdvanceEffectBase(&trial->mArrow);
    UpdatePinnedCharacters(trial);
    if (trial->mSucceeded != 0 && trial->mEndDone != 0) {
        return 4;
    }
    if (trial->mFailed != 0 && trial->mEndDone != 0) {
        return 5;
    }
    if (trial->mEndRequested != 0) {
        return 6;
    }
    if (held != 0) {
        return 3;
    }
    if (busy != 0) {
        return 2;
    }
    return 1;
}

void DrawTrialArrow(Trial *trial) {
    if (trial->mMap != NULL) {
        MapCamera *camera = gMapMgr->mMainCamera;
        if (camera != NULL) {
            if (camera->SetupMapView(trial->mMap) != FALSE) {
                Vec3 *position = trial->mArrow.GetPosition();
                DrawOrAddZSort(trial->mArrow, position->z, 3);
                camera->ReleaseMapView();
            }
        }
    }
}

// Records and deletes every character that is no longer active, except kind 3.
void RemoveInactiveCharacters(Trial *trial) {
    Pokemon *character = trial->mMap->GetPokemonList()->mFirst;
    Pokemon *next;
    while (character != NULL) {
        next = character->mNext;
        if ((character->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) == 0 && character->mKind != POKEMON_KIND_ASSIST) {
            if (character->IsCaptured() != FALSE) {
                AddRemovedRecord(trial, character, TRUE);
                trial->mTrialCaptureCount++;
                trial->mCaptureCount++;
                trial->mCapturedSinceCutCount++;
                if (trial->mKeepsBestResults != 0 && character->GetWazaKind() == WAZA_KIND_HEAL) {
                    s32 points = character->mExtraLoopCount - 1;
                    if (points > 0) {
                        if (points > 10) {
                            points = 10;
                        }
                        trial->mPendingHp += points;
                    }
                }
            } else {
                AddRemovedRecord(trial, character, FALSE);
            }
            if (trial->mKeepsStats != 0) {
                AddStat(gPlayStats, 0x11000006, character->mTotalLoopCount);
            }
            trial->mMap->RecordCapture(character);
            delete character;
        }
        character = next;
    }
}

void ClearRemovedRecords(Trial *trial) {
    s32 i;
    trial->mRemovedIndex = 0;
    for (i = 0; i < 32; i++) {
        trial->mRemovedRecords[i].mCharacterId = 0;
        trial->mRemovedRecords[i].mSpeciesNo = 0;
    }
}

void AddRemovedRecord(Trial *trial, Pokemon *character, u8 flag) {
    trial->mRemovedRecords[trial->mRemovedIndex].mCharacterId = character->GetCharacterId();
    trial->mRemovedRecords[trial->mRemovedIndex].mSpeciesNo = character->GetNoInKind();
    trial->mRemovedRecords[trial->mRemovedIndex].mCaptured = flag;
    trial->mRemovedIndex++;
    if (trial->mRemovedIndex == 32) {
        trial->mRemovedIndex = 0;
    }
}

// Pays out the pending HP a point at a time; what is left is dropped once HP is full.
void UpdateHpRecovery(Trial *trial) {
    s32 changed = FALSE;
    if (trial->mPendingHp > 0) {
        if (trial->mHpTimer != 0) {
            trial->mHpTimer--;
        } else {
            MenuMgr *menu = gMenuMgr;
            if (menu->mHp == menu->mHpGauge.mHpMax) {
                trial->mPendingHp = 0;
                trial->mHpTimer = 0;
                changed = TRUE;
            } else {
                IncrementMenuHpGaugeHp(gMenuMgr);
                trial->mSound.Play(SE_ICON_HEAL);
                trial->mPendingHp--;
                trial->mHpTimer = 10;
                changed = TRUE;
            }
        }
    }
    if (changed != 0) {
        if (trial->mPendingHp > 0) {
            if (trial->mHpEffectOn == 0) {
                SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, TRUE);
                trial->mHpEffectOn = TRUE;
            }
        } else if (trial->mHpEffectOn != 0) {
            SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, FALSE);
            trial->mHpEffectOn = FALSE;
        }
    }
}

Map *GetTrialMap(Trial *trial) {
    return trial->mMap;
}

void PlaySharedStream(void *owner, s32 number, BOOL isStreamNo) {
    PlayStream(gStreamSound, number, isStreamNo);
}

BOOL IsSharedStreamPlaying(void *owner) {
    return IsStreamPlaying(gStreamSound);
}

void StopSharedStream(void *owner, s32 fadeFrames) {
    StopStream(gStreamSound, fadeFrames);
}

StreamSound::StreamSound() {
    CompressibleFile file;
    InitFile(&file);
    gStreamSound = this;
    mSetupStatus = -1;
    mNextPlayerIndex = 0;
    mVolume = 0x7f;
    mSoundHeap = NULL;
    InitStreamHeap(this);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void InitStreamHeap(StreamSound *stream) {
    stream->mHeapBuffer = AllocBlock(0x20e0);
    stream->mSoundHeap = NNS_SndHeapCreate((void *) (((u32) stream->mHeapBuffer + 31) & ~31), 0x20c0);
    InitStrmPlayers(10, stream->mSoundHeap);
    InitStrmHandle(&stream->mStrmPlayer);
    stream->mSetupStatus = 0;
}
