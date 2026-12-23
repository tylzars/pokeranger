#include "main/code_020a86a0.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_02001650.h"
#include "main/code_0206fd84.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_02098a3c.h"
#include "main/code_02001afc.h"
#include "main/code_0209abc0.h"

#pragma thumb on

// Runs one command of a trial and returns the command to run next
TrialCommand *ExecTrialCommand(Trial *trial, TrialCommand *command) {
    s32 value;
    s32 slot;
    UnkStruct_0204774c *map;
    UnkStruct_020f1878 *input;
    Unk02001af4 *keys;
    Unk02001af4 *onKeys;
    Unk02001af4 *offKeys;
    Unk02001af4 *enabledKeys;
    switch (command->mKind) {
        case 3:
            trial->mStartPending = 1;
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

        case 4:
            if (command->mVariant == 7) {
                trial->mHoldTimer = command->mArg1;
                trial->mHeld = 0;
            } else if (command->mVariant == 8) {
                trial->mHoldTimer = 0;
                trial->mHeld = 1;
            } else if (command->mVariant == 17) {
                trial->mHoldTimer = 0;
                trial->mHeld = 0;
            }
            command++;
            break;

        case 5:
            trial->mCommandTimer = command->mArg1;
            command++;
            break;

        case 6:
            if (command->mVariant == 9) {
                trial->mSucceeded = 1;
            } else if (command->mVariant == 10) {
                trial->mFailed = 1;
            } else if (command->mVariant == 13) {
                trial->mNextTrialId = command->mArg1;
                trial->mEndRequested = 1;
            } else if (command->mVariant == 12) {
                trial->mEndRequested = 1;
            }
            break;

        case 7:

        case 8:
            AddTrialCondition(trial, command->mKind, command->mVariant, command->mArg1, command->mArg2, command->mArg3);
            command++;
            break;

        case 10:
            command++;
            break;

        case 11:
            if (command->mVariant == 16) {
                trial->mUseTimer = 1;
                trial->mUnk_2ec = 0;
                trial->mMap->func_v31(command->mArg1 * 60);
                trial->mMap->func_v27(0);
            } else if (command->mVariant == 17) {
                trial->mUseTimer = 0;
                trial->mUnk_2ec = 0;
            } else if (command->mVariant == 62) {
                trial->mUseTimer = 0;
                trial->mUnk_2ec = 1;
                trial->mMap->func_v31(command->mArg1 * 60);
                trial->mMap->func_v27(1);
            }
            command++;
            break;

        case 15:
            if (command->mVariant == 16) {
                trial->mUseHp = 1;
                value = command->mArg1;
                if (value <= 0) {
                    value = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[trial->mPlayerIndex] * 0x9f0 +
                                       0x60d8));
                }
                func_02070884(data_020f4724, value);
                func_02070878(data_020f4724, value);
            } else if (command->mVariant == 17) {
                trial->mUseHp = 0;
            } else if (command->mVariant == 91) {
                value = command->mArg1;
                if (value == 0) {
                    value = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0 + 0x60d8));
                }
                func_02070878(data_020f4724, value);
            } else if (command->mVariant == 76) {
                value = command->mArg1;
                if (value == 0) {
                    value = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0 + 0x60d0));
                }
                func_02070884(data_020f4724, value);
            }
            command++;

        case 2:
            if (command->mVariant != 21 && command->mVariant != 9 && command->mVariant != 10) {
                if (command->mVariant == 22) {
                    ShowMessageWithArgs(6, command->mArg1, 0, 0, 0, 0);
                    map = trial->mMap;
                    map->mUnk_1a1c = 3;
                    map->mUnk_1a20 = 30;
                    data_020f18c8->vfunc_43(trial->mPlayerIndex, 0);
                    data_020f18c8->vfunc_44(trial->mPlayerIndex, 0);
                } else if (command->mVariant == 23) {
                    CloseMessageWindow(6);
                    map = trial->mMap;
                    map->mUnk_1a1c = 1;
                    map->mUnk_1a20 = 30;
                    data_020f18c8->vfunc_43(trial->mPlayerIndex, 1);
                    data_020f18c8->vfunc_44(trial->mPlayerIndex, 1);
                }
            }
            command++;
            break;

        case 23:

        case 24:
            slot = command->mKind - 22;
            if (command->mVariant == 66) {
                func_020a8df0(trial, trial->mMap, slot);
            } else if (command->mVariant == 67) {
                func_020a8d60(trial, trial->mMap, slot, command->mArg1, command->mArg2, command->mArg3);
            } else if (command->mVariant == 68) {
                func_020a8d10(trial, trial->mMap, slot);
            } else if (command->mVariant == 69) {
                func_020a8cb4(trial, trial->mMap, slot, command->mArg1);
            }
            command++;
            break;

        case 21:
            if (command->mVariant == 17) {
                data_020f1878->mUnk_1c.mUnk_00 = 1;
                data_020f1878->mUnk_54.mUnk_00 = 1;
            } else if (command->mVariant == 16) {
                input = data_020f1878;
                keys = &input->mUnk_1c;
                keys->mUnk_01 = (input->mUnk_1c.mUnk_00 = 0);
                input = data_020f1878;
                keys = &input->mUnk_54;
                enabledKeys = keys;
                keys->mUnk_01 = (enabledKeys->mUnk_00 = 0);
            } else if (command->mVariant == 80) {
                data_020f1878->mUnk_1c.mUnk_01 = 1;
                data_020f1878->mUnk_54.mUnk_01 = 1;
            } else if (command->mVariant == 60) {
                trial->mUseDemoPen = 0;
                func_0200188c(data_020f1878, 0);
                input = data_020f1878;
                keys = &input->mUnk_1c;
                keys->mUnk_01 = (input->mUnk_1c.mUnk_00 = 0);
                input = data_020f1878;
                keys = &input->mUnk_54;
                offKeys = keys;
                keys->mUnk_01 = (offKeys->mUnk_00 = 0);
            } else if (command->mVariant == 61) {
                trial->mUseDemoPen = 1;
                trial->mUsedDemoPen = 1;
                func_0200188c(data_020f1878, 1);
                func_02001870(data_020f1878, command->mArg1);
                input = data_020f1878;
                keys = &input->mUnk_1c;
                keys->mUnk_01 = (input->mUnk_1c.mUnk_00 = 0);
                input = data_020f1878;
                keys = &input->mUnk_54;
                onKeys = keys;
                keys->mUnk_01 = (onKeys->mUnk_00 = 0);
            }
            command++;
            break;

        case 28:
            if (command->mVariant == 77) {
                data_020f18c8->vfunc_84(command->mArg2, command->mArg3);
            } else if (command->mVariant == 78) {
                data_020f18c8->vfunc_85(command->mArg1);
            }
            command++;
            break;

        case 29:
            if (command->mVariant == 79) {
                while ((command - 1)->mKind != 3) {
                    command--;
                }
            }
            break;

        case 31:
            if (command->mVariant == 16) {
                trial->mMap->func_v72(0);
            } else if (command->mVariant == 17) {
                trial->mMap->func_v72(1);
            }
            command++;
            break;

        case 32:
            if (command->mVariant == 16) {
                trial->mMap->func_v76(1);
            } else if (command->mVariant == 17) {
                trial->mMap->func_v76(0);
            }
            command++;
            break;
    }

    return command;
}

#pragma thumb off
