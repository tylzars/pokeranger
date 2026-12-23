#include "main/code_020a7828.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a7f7c.h"
#include "main/code_020a86a0.h"
#include "main/code_020b2bb8.h"
#include "main/code_02001650.h"
#include "main/code_02002e00.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_0206fd84.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"
#include "main/code_020b7ce0.h"

#pragma thumb on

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

#pragma thumb off
