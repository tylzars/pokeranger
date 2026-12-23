#include "main/code_020a7f7c.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02007010.h"
#include "main/code_01ff8000.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0206fd84.h"
#include "main/code_0201dba4.h"
#include "main/code_02047210.h"
#include "main/code_02001afc.h"
#include "main/code_020a7828.h"

#pragma thumb on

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

#pragma thumb off
