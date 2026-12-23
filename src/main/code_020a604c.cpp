#include "main/code_020346f0.h"
#include "main/code_020a604c.h"
#include "main/code_020a5c54.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a86a0.h"
#include "main/code_020a7f7c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b7ccc.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b44a0.h"
#include "main/code_020071b0.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201f8d4.h"
#include "main/code_0205f778.h"
#include "main/code_020621d8.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_0206fd84.h"
#include "main/code_0209abc0.h"
#include "main/code_02053f40.h"
#include "code_020cbe2c.h"
#include "code_020be510.h"
#include "code_020bfaf0.h"
#include "file_archive_access_7.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_0209b2f0.h"
#include "main/code_020148d4.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_020b7ce0.h"
#include "main/code_020a7828.h"
#include "main/code_0202c42c.h"

#pragma thumb on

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
