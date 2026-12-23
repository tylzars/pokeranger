#include "main/code_020a7828.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a7f7c.h"
#include "main/code_020a86a0.h"
#include "main/code_020b2bb8.h"
#include "main/code_02001650.h"
#include "main/code_02002e00.h"
#include "main/code_02007818.h"
#include "main/code_0206fd84.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"

#pragma thumb on

void SetupTrialMap(Trial *trial) {
    TrialMapParams params;
    TrialSpawnPick picks[32];
    TrialSpawnPick secondPicks[32];
    TrialCommand *command;
    Unk02003260A *character;
    TrialCommand *next;
    Unk02001af4 *input;
    UnkStruct_020f1878 *inputMgr;
    s32 lineParam;
    s32 i;
    s32 pickCount;
    s32 j;
    s32 k;
    u32 extraGroupId;
    Unk02001af4 *otherInput;
    trial->mHasMap = TRUE;
    lineParam = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[trial->mPlayerIndex] * 0x9f0 + 0x60d4));
    for (i = 0; i < 8; i++) {
        trial->mCharacters[i].mPinned = FALSE;
    }

    params.mUnk_000 = 2;
    params.mUnk_008 = 2;
    params.mUnk_00c[0] = 0;
    params.mUnk_00c[1] = 0;
    params.mUnk_00c[2] = 0;
    params.mUnk_00c[3] = 0;
    params.mTime = 60;
    params.mUnk_014 = trial->mPlayerIndex;
    params.mSpawnCount = 0;
    params.mSecondSpawnCount = 0;
    params.mUnk_020[1] = 0;
    params.mUnk_020[2] = 0;
    params.mUnk_020[3] = 0;
    params.mUnk_020[4] = 0;
    params.mUnk_020[5] = 0;
    params.mUnk_020[6] = 0;
    params.mUnk_020[7] = 0;
    params.mUnk_020[8] = 0;
    params.mUnk_020[9] = 0;
    params.mUnk_020[10] = 0;
    params.mUnk_020[11] = 1;
    params.mUnk_020[13] = trial->mKeepsStats;
    params.mUnk_018 = 0;
    params.mUnk_020[12] = 0;
    if (trial->mTrialId == 20 || trial->mTrialId == 21 || trial->mTrialId == 23) {
        params.mUnk_020[10] = 1;
    }
    func_02070884(data_020f4724,
                  *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[trial->mPlayerIndex] * 0x9f0 + 0x60d0)));
    func_02070878(data_020f4724,
                  *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[trial->mPlayerIndex] * 0x9f0 + 0x60d0)));
    func_0207082c(data_020f4724, 0);
    func_02070820(data_020f4724, 0);
    func_02070814(data_020f4724, 0);
    command = trial->mCommands;
    while (command->mKind != 3) {
// runs the set-up commands up to the start command, then creates the map
        switch (command->mKind) {
            case 1:
                params.mUnk_000 = command->mArg1;
                command++;
                break;

            case 21:
                if (command->mVariant == 17) {
                    data_020f1878->mUnk_1c.mUnk_00 = 1;
                    data_020f1878->mUnk_54.mUnk_00 = 1;
                } else if (command->mVariant == 16) {
                    inputMgr = data_020f1878;
                    input = &inputMgr->mUnk_1c;
                    input->mUnk_01 = (inputMgr->mUnk_1c.mUnk_00 = 0);
                    inputMgr = data_020f1878;
                    otherInput = &inputMgr->mUnk_54;
                    input = otherInput;
                    input->mUnk_01 = (otherInput->mUnk_00 = 0);
                } else if (command->mVariant == 80) {
                    data_020f1878->mUnk_1c.mUnk_01 = 1;
                    data_020f1878->mUnk_54.mUnk_01 = 1;
                }
                command++;
                break;

            case 28:
                if (command->mVariant == 77) {
                    trial->mUnk_2e0 = command->mArg2;
                } else if (command->mVariant == 78) {
                    trial->mUnk_2e0 = 0x11000;
                }
                command++;
                break;

            case 11:
                if (command->mVariant == 16) {
                    trial->mUseTimer = TRUE;
                    trial->mUnk_2ec = FALSE;
                    params.mTime = command->mArg1 * 60;
                } else if (command->mVariant == 17) {
                    trial->mUseTimer = FALSE;
                    trial->mUnk_2ec = FALSE;
                    params.mTime = 0x1734;
                } else if (command->mVariant == 62) {
                    trial->mUseTimer = TRUE;
                    trial->mUnk_2ec = TRUE;
                    params.mTime = command->mArg1 * 60;
                    params.mUnk_020[1] = 1;
                }
                command++;
                break;

            case 27:
                if (command->mVariant == 16) {
                    params.mUnk_020[3] = 1;
                } else {
                    params.mUnk_020[3] = 0;
                }
                command++;
                break;

            case 15:
                if (command->mVariant == 16) {
                    trial->mUseHp = TRUE;
                    k = command->mArg1;
                    if (k <= 0) {
                        k = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[trial->mPlayerIndex] * 0x9f0 +
                                       0x60d8));
                    }
                    func_0207089c(data_020f4724, k, k);
                } else if (command->mVariant == 17) {
                    trial->mUseHp = FALSE;
                } else if (command->mVariant == 91) {
                    k = command->mArg1;
                    if (k == 0) {
                        k = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0 + 0x60d8));
                    }
                    func_02070878(data_020f4724, k);
                } else if (command->mVariant == 76) {
                    k = command->mArg1;
                    if (k == 0) {
                        k = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0 + 0x60d0));
                    }
                    func_02070884(data_020f4724, k);
                }
                command++;
                break;

            case 16:
                if (command->mVariant == 16) {
                    params.mUnk_020[6] = 1;
                    trial->mUnk_2ee = TRUE;
                } else if (command->mVariant == 17) {
                    params.mUnk_020[6] = 0;
                    trial->mUnk_2ee = FALSE;
                }
                command++;
                break;

            case 12:
                if (command->mVariant == 2 || command->mVariant == 35) {
                    pickCount = PickTrialSpawns(trial, command->mVariant, command->mArg1, picks, command->mArg3);
                    for (j = 0; j < pickCount; j++) {
                        if (params.mSpawnCount < 8) {
                            params.mSpawns[params.mSpawnCount].mSpecies = picks[j].mSpecies;
                            params.mSpawns[params.mSpawnCount].mUnk_18 = picks[j].mUnk_04;
                            params.mSpawns[params.mSpawnCount].mUnk_1a = picks[j].mUnk_08 * 60;
                            params.mSpawns[params.mSpawnCount].mUnk_04 = 0;
                            params.mSpawns[params.mSpawnCount].mPosX = func_020b2bb8(&trial->mRandom, 96) << 9;
                            params.mSpawns[params.mSpawnCount].mPosY = 0;
                            params.mSpawns[params.mSpawnCount].mPosZ = func_020b2bb8(&trial->mRandom, 64) << 9;
                            params.mSpawns[params.mSpawnCount].mUnk_14 = 0x3244;
                            params.mSpawns[params.mSpawnCount].mUnk_1c = 0;
                            params.mSpawnCount++;
                        }
                    }

                } else if (command->mVariant == 52) {
                    if (command->mArg2 > 0) {
                        trial->mSpawnGroup = gTrialData->mUnk_14 + (command->mArg1 - 1000);
                        trial->mSpawnTimer = 0;
                        trial->mSpawnInterval = command->mArg2;
                    } else {
                        trial->mSpawnGroup = NULL;
                    }
                } else if (command->mVariant == 37) {
                    if (command->mArg2 > 0) {
                        extraGroupId = command->mArg1;
                        trial->mExtraGroup = gTrialData->mUnk_14 + (extraGroupId - 1000);
                        trial->mExtraInterval = command->mArg2;
                        trial->mExtraRemaining = command->mArg3;
                    } else {
                        trial->mExtraGroup = NULL;
                    }
                } else if (command->mVariant == 30) {
                    pickCount = PickTrialSpawns(trial, command->mVariant, command->mArg1, secondPicks, command->mArg3);
                    for (j = 0; j < pickCount; j++) {
                        if (params.mSpawnCount < 32) {
                            params.mSecondSpawns[params.mSecondSpawnCount].mSpecies = secondPicks[j].mSpecies;
                            params.mSecondSpawns[params.mSecondSpawnCount].mIsPartner =
                                (command->mArg1 == 236) ? (1) : (0);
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
                } else if (command->mVariant == 38) {
                    trial->mSpawnLimit = command->mArg1;
                }
                command++;
                break;

            case 17:
                if (command->mVariant == 16) {
                    params.mUnk_020[5] = 1;
                } else if (command->mVariant == 17) {
                    params.mUnk_020[5] = 0;
                }
                command++;
                break;

            case 25:
                if (command->mVariant == 70) {
                    if (command->mArg1 > 0) {
                        lineParam = command->mArg1;
                    }
                } else if (command->mVariant == 74) {
                    params.mUnk_020[4] = 1;
                } else if (command->mVariant == 75) {
                    params.mUnk_020[4] = 0;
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
                    params.mUnk_020[2] = 0;
                } else if (command->mArg1 == 52) {
                    params.mUnk_020[2] = 1;
                }
                command++;
                break;

            case 23:

            case 24:
                i = command->mKind - 22;
                if (command->mVariant == 66) {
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
        func_02070884(data_020f4724, trial->mStartHp);
    }
    if (trial->mStartTime != -1) {
        params.mTime = trial->mStartTime;
    }
    trial->mMap = (UnkStruct_0204774c *) func_0204774c(data_020f44bc, (Unk0204efa8A *) &params);
    trial->mMap->func_v46(lineParam);
    trial->mCharacterCount = params.mSpawnCount;
    j = 0;
    character = *trial->mMap->func_v10();
    while (character != NULL) {
        k = trial->mCharacterCount - j - 1;
        SetCharacterHandle(&trial->mCharacters[k].mRef, character);
        trial->mCharacters[k].mLeaving = FALSE;
        if (trial->mCharacters[k].mPinned != 0) {
            func_02002e00(data_020f1884, character);
            trial->mCharacters[k].mPinX = character->vfunc_130()->x;
            trial->mCharacters[k].mPinZ = character->vfunc_130()->z;
        }
        j++;
        character = (Unk02003260A *) character->mUnk_490;
    }

    trial->mUnk_2f5 = TRUE;
}

#pragma thumb off
