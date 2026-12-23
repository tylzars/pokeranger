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
#include "main/code_02001afc.h"

#pragma thumb on

TrialCommand *ExecTrialMapCommands(Trial *trial, TrialCommand *command) {
    TrialMapParams params;
    TrialSpawnPick picks[32];
    s32 running;
    s32 pickCount;
    s32 j;
    s32 effect;
    s32 secondCount;
    s32 maxLineLength;

    running = TRUE;
    params.mSpawnCount = 0;
    params.mSecondSpawnCount = 0;
    params.mUnk_020[0] = running;
    params.mUnk_020[4] = 0;
    params.mUnk_020[8] = 0;
    params.mUnk_020[7] = 0;
    params.mUnk_020[9] = 0;
    params.mUnk_020[10] = 0;
    params.mUnk_018 = 0;
    params.mUnk_020[12] = 0;
    while (running) {
        switch (command->mKind) {
            case 12:
                if (command->mVariant == 2 || command->mVariant == 35) {
                    pickCount = PickTrialSpawns(trial, command->mVariant, command->mArg1, picks, command->mArg3);
                    for (j = 0; j < pickCount; j++) {
                        if (params.mSpawnCount < 8) {
                            params.mSpawns[params.mSpawnCount].mSpecies = picks[j].mSpecies;
                            params.mSpawns[params.mSpawnCount].mUnk_18 = picks[j].mUnk_04;
                            params.mSpawns[params.mSpawnCount].mUnk_1a = picks[j].mUnk_08 * 60;
                            params.mSpawns[params.mSpawnCount].mUnk_04 = 0;
                            params.mSpawns[params.mSpawnCount].mPosX = RandomSigned(&trial->mRandom, 96) << 9;
                            params.mSpawns[params.mSpawnCount].mPosY = 0;
                            params.mSpawns[params.mSpawnCount].mPosZ = RandomSigned(&trial->mRandom, 64) << 9;
                            params.mSpawns[params.mSpawnCount].mUnk_14 = 0x3244;
                            params.mSpawns[params.mSpawnCount].mUnk_1c = 0;
                            params.mSpawnCount++;
                        }
                    }
                } else if (command->mVariant == 52) {
                    if (command->mArg2 > 0) {
                        trial->mSpawnGroup = gTrialData->mGroups + (command->mArg1 - FIRST_SPAWN_GROUP_ID);
                        trial->mSpawnTimer = 0;
                        trial->mSpawnInterval = command->mArg2;
                    } else {
                        trial->mSpawnGroup = NULL;
                    }
                } else if (command->mVariant == 37) {
                    if (command->mArg2 > 0) {
                        trial->mExtraGroup = gTrialData->mGroups + (command->mArg1 - FIRST_SPAWN_GROUP_ID);
                        trial->mExtraInterval = command->mArg2;
                        trial->mExtraRemaining = command->mArg3;
                    } else {
                        trial->mExtraGroup = NULL;
                    }
                } else if (command->mVariant == 30) {
                    secondCount = PickTrialSpawns(trial, command->mVariant, command->mArg1, picks, command->mArg3);
                    for (j = 0; j < secondCount; j++) {
                        if (params.mSpawnCount < 32) {
                            params.mSecondSpawns[params.mSecondSpawnCount].mSpecies = picks[j].mSpecies;
                            params.mSecondSpawns[params.mSecondSpawnCount].mIsPartner =
                                command->mArg1 == PARTNER_SPECIES_ID ? 1 : 0;
                            params.mSecondSpawns[params.mSecondSpawnCount].mUnk_06 = -1;
                            params.mSecondSpawnCount++;
                        }
                    }
                } else if (command->mVariant == 31) {
                    if (params.mSpawnCount != 0) {
                        params.mSpawns[params.mSpawnCount - 1].mPosX = command->mArg1 << 9;
                        params.mSpawns[params.mSpawnCount - 1].mPosY = command->mArg2 << 9;
                        params.mSpawns[params.mSpawnCount - 1].mPosZ = -command->mArg3 << 9;
                    }
                } else if (command->mVariant == 32) {
                } else if (command->mVariant == 33) {
                    trial->mUnk_344 = command->mArg1;
                    trial->mIntervalCut = command->mArg2;
                    trial->mMinSpawnInterval = command->mArg3;
                    trial->mUnk_370 = 0;
                } else if (command->mVariant == 34) {
                    if (command->mArg1 == 0) {
                        trial->mMap->func_v20();
                    } else {
                        trial->mMap->func_v19(command->mArg1);
                    }
                } else if (command->mVariant == 38) {
                    trial->mSpawnLimit = command->mArg1;
                }
                command++;
                break;
            case 22:
                if (command->mVariant == 62) {
                    Vec3 upPos = trial->mMap->mUnk_19ec;
                    upPos.x += (command->mArg1 + 128) << 9;
                    upPos.z += (96 - command->mArg2) << 9;
                    SetBillboardPosition(&trial->mArrow, &upPos);
                    trial->mArrow.mAngle = 0;
                    trial->mArrow.mDrawFlags &= ~1;
                    RestartBillboardAnim(&trial->mArrow);
                    AdvanceBillboardAnim(&trial->mArrow);
                    trial->mArrow.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                    trial->mUnk_2d8 = 60;
                } else if (command->mVariant == 63) {
                    Vec3 downPos = trial->mMap->mUnk_19ec;
                    downPos.x += (command->mArg1 + 128) << 9;
                    downPos.z += (96 - command->mArg2) << 9;
                    SetBillboardPosition(&trial->mArrow, &downPos);
                    trial->mArrow.mAngle = -0x8000;
                    trial->mArrow.mDrawFlags &= ~1;
                    RestartBillboardAnim(&trial->mArrow);
                    AdvanceBillboardAnim(&trial->mArrow);
                    trial->mArrow.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                    trial->mUnk_2d8 = 60;
                } else if (command->mVariant == 64) {
                    Vec3 rightPos = trial->mMap->mUnk_19ec;
                    rightPos.x += (command->mArg1 + 128) << 9;
                    rightPos.z += (96 - command->mArg2) << 9;
                    SetBillboardPosition(&trial->mArrow, &rightPos);
                    trial->mArrow.mAngle = 0x4000;
                    trial->mArrow.mDrawFlags &= ~1;
                    RestartBillboardAnim(&trial->mArrow);
                    AdvanceBillboardAnim(&trial->mArrow);
                    trial->mArrow.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                    trial->mUnk_2d8 = 60;
                } else if (command->mVariant == 65) {
                    Vec3 leftPos = trial->mMap->mUnk_19ec;
                    leftPos.x += (command->mArg1 + 128) << 9;
                    leftPos.z += (96 - command->mArg2) << 9;
                    SetBillboardPosition(&trial->mArrow, &leftPos);
                    trial->mArrow.mAngle = -0x4000;
                    trial->mArrow.mDrawFlags &= ~1;
                    RestartBillboardAnim(&trial->mArrow);
                    AdvanceBillboardAnim(&trial->mArrow);
                    trial->mArrow.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                    trial->mUnk_2d8 = 60;
                } else if (command->mVariant == 17) {
                    trial->mArrow.mDrawFlags |= 1;
                }
                command++;
                break;
            case 17:
                if (command->mVariant == 16) {
                    trial->mMap->func_v45(1);
                    trial->mMap->func_v54(0);
                } else if (command->mVariant == 17) {
                    trial->mMap->func_v45(0);
                    trial->mMap->func_v54(1);
                }
                command++;
                break;
            case 25:
                if (command->mVariant == 70) {
                    maxLineLength = command->mArg1;
                    if (maxLineLength == 0) {
                        maxLineLength = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[trial->mPlayerIndex]]
                                            .mLineLengthLimit;
                    }
                    trial->mMap->func_v46(maxLineLength);
                } else if (command->mVariant == 74) {
                    trial->mMap->func_v49(1);
                } else if (command->mVariant == 75) {
                    trial->mMap->func_v49(0);
                } else if (command->mVariant == 71) {
                    func_0207082c(data_020f4724, command->mArg1);
                    func_02070820(data_020f4724, command->mArg2);
                } else if (command->mVariant == 72) {
                    func_02070814(data_020f4724, command->mArg1);
                }
                command++;
                break;
            case 26:
                if (command->mVariant == 53) {
                    trial->mMap->func_v47(0);
                } else if (command->mVariant == 52) {
                    trial->mMap->func_v47(1);
                }
                command++;
                break;
            case 30:
                if (command->mVariant == 81) {
                    if (trial->mMapActionRunning == 0) {
                        trial->mMap->func_v65();
                        trial->mMapActionRunning = TRUE;
                        running = FALSE;
                    } else if (trial->mMap->func_v66() != 0) {
                        trial->mCommandTimer = 1;
                        running = FALSE;
                    } else {
                        trial->mMapActionRunning = FALSE;
                        command++;
                    }
                } else if (command->mVariant == 5 || command->mVariant == 82) {
                    if (trial->mMapActionRunning == 0) {
                        if (command->mVariant == 5) {
                            effect = 13;
                        } else if (command->mVariant == 82) {
                            effect = 14;
                        }
                        trial->mMap->func_v67(effect);
                        trial->mMapActionRunning = TRUE;
                        running = FALSE;
                    } else if (trial->mMap->func_v68() != 0) {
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
        trial->mMap->func_v43(&params);
        trial->mSpawnCount += params.mSpawnCount;
    }
    return command;
}

#pragma thumb off
