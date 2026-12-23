#include "main/code_020a86a0.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_02001650.h"
#include "main/code_0206fd84.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02098a3c.h"
#include "main/code_02001afc.h"
#include "main/code_0209abc0.h"
#include "main/code_020a604c.h"
#include "main/code_0201dba4.h"

#pragma thumb on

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
            if (command->mVariant == 3) {
                trial->mStartEffect = 8;
                trial->mStartEffectArg = command->mArg1;
            } else if (command->mVariant == 79) {
                trial->mStartEffect = 9;
                trial->mStartEffectArg = 0;
            } else if (command->mVariant == 4) {
                trial->mStartEffect = 1;
                trial->mStartEffectArg = 0;
            } else {
                trial->mStartEffect = 0;
            }
            trial->mHoldTimer = 0;
            command++;
            break;

        case TRIAL_COMMAND_HOLD:
            if (command->mVariant == 7) {
                trial->mHoldTimer = command->mArg1;
                trial->mHeld = FALSE;
            } else if (command->mVariant == 8) {
                trial->mHoldTimer = 0;
                trial->mHeld = TRUE;
            } else if (command->mVariant == 17) {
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
            } else if (command->mVariant == 13) {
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

        case 10:
            command++;
            break;

        case TRIAL_COMMAND_TIMER:
            if (command->mVariant == 16) {
                trial->mUseTimer = TRUE;
                trial->mTimeCountsUp = 0;
                trial->mMap->SetTimeLimit(command->mArg1 * 60);
                trial->mMap->SetTimeCountsUp(0);
            } else if (command->mVariant == 17) {
                trial->mUseTimer = FALSE;
                trial->mTimeCountsUp = 0;
            } else if (command->mVariant == 62) {
                trial->mUseTimer = FALSE;
                trial->mTimeCountsUp = 1;
                trial->mMap->SetTimeLimit(command->mArg1 * 60);
                trial->mMap->SetTimeCountsUp(1);
            }
            command++;
            break;

        case TRIAL_COMMAND_HP:
            if (command->mVariant == 16) {
                trial->mUseHp = TRUE;
                value = command->mArg1;
                if (value <= 0) {
                    value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[trial->mPlayerIndex]].mHpMax;
                }
                SetMenuHpGaugeHp(gMenuMgr, value);
                SetMenuHpGaugeHpMax(gMenuMgr, value);
            } else if (command->mVariant == 17) {
                trial->mUseHp = FALSE;
            } else if (command->mVariant == 91) {
                value = command->mArg1;
                if (value == 0) {
                    value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mHpMax;
                }
                SetMenuHpGaugeHpMax(gMenuMgr, value);
            } else if (command->mVariant == 76) {
                value = command->mArg1;
                if (value == 0) {
                    value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]].mHp;
                }
                SetMenuHpGaugeHp(gMenuMgr, value);
            }
            command++;

        case TRIAL_COMMAND_MESSAGE:
            if (command->mVariant != 21 && command->mVariant != 9 && command->mVariant != 10) {
                if (command->mVariant == 22) {
                    ShowMessageWithArgs(6, command->mArg1, 0, 0, 0, 0);
                    map = trial->mMap;
                    map->mFgmFadeState = MAP_FGM_FADE_STATE_HALF;
                    map->mFgmFadeTimer = 30;
                    gModeMgr->SetMenuItem19Enabled(trial->mPlayerIndex, FALSE);
                    gModeMgr->SetMenuItem18Enabled(trial->mPlayerIndex, FALSE);
                } else if (command->mVariant == 23) {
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
            if (command->mVariant == 66) {
                PinCharacter(trial, trial->mMap, slot);
            } else if (command->mVariant == 67) {
                MoveTrialCharacterToPoint(trial, trial->mMap, slot, command->mArg1, command->mArg2, command->mArg3);
            } else if (command->mVariant == 68) {
                UnpinCharacter(trial, trial->mMap, slot);
            } else if (command->mVariant == 69) {
                StartCharacterLeaving(trial, trial->mMap, slot, command->mArg1);
            }
            command++;
            break;

        case TRIAL_COMMAND_INPUT:
            if (command->mVariant == 17) {
                gInputMgr->mInput.mDisabled = TRUE;
                gInputMgr->mCaptureLineInput.mDisabled = TRUE;
            } else if (command->mVariant == 16) {
                input = gInputMgr;
                keys = &input->mInput;
                keys->mKeysDisabled = (input->mInput.mDisabled = FALSE);
                input = gInputMgr;
                keys = &input->mCaptureLineInput;
                enabledKeys = keys;
                keys->mKeysDisabled = (enabledKeys->mDisabled = FALSE);
            } else if (command->mVariant == 80) {
                gInputMgr->mInput.mKeysDisabled = TRUE;
                gInputMgr->mCaptureLineInput.mKeysDisabled = TRUE;
            } else if (command->mVariant == 60) {
                trial->mUseDemoPen = FALSE;
                SetDemoPenEnabled(gInputMgr, FALSE);
                input = gInputMgr;
                keys = &input->mInput;
                keys->mKeysDisabled = (input->mInput.mDisabled = FALSE);
                input = gInputMgr;
                keys = &input->mCaptureLineInput;
                offKeys = keys;
                keys->mKeysDisabled = (offKeys->mDisabled = FALSE);
            } else if (command->mVariant == 61) {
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
            if (command->mVariant == 77) {
                gModeMgr->StartSoundSeqById(command->mArg2, command->mArg3);
            } else if (command->mVariant == 78) {
                gModeMgr->StopCurrentSoundSeq(command->mArg1);
            }
            command++;
            break;

        case TRIAL_COMMAND_REWIND:
            if (command->mVariant == 79) {
                while ((command - 1)->mKind != TRIAL_COMMAND_START) {
                    command--;
                }
            }
            break;

        case TRIAL_COMMAND_PICK_MESSAGE:
            if (command->mVariant == 16) {
                trial->mMap->SetPickMessageHidden(FALSE);
            } else if (command->mVariant == 17) {
                trial->mMap->SetPickMessageHidden(TRUE);
            }
            command++;
            break;

        case TRIAL_COMMAND_LINE_TYPE_TIMER:
            if (command->mVariant == 16) {
                trial->mMap->SetLineTypeTimerEnabled(1);
            } else if (command->mVariant == 17) {
                trial->mMap->SetLineTypeTimerEnabled(0);
            }
            command++;
            break;
    }

    return command;
}

#pragma thumb off
