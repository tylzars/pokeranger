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
Unk020a7828C *ExecTrialCommand(UnkStruct_020a7828 *trial, Unk020a7828C *command) {
    s32 value;
    s32 slot;
    UnkStruct_0204774c *map;
    UnkStruct_020f1878 *input;
    Unk02001af4 *keys;
    Unk02001af4 *onKeys;
    Unk02001af4 *offKeys;
    Unk02001af4 *enabledKeys;
    switch (command->mUnk_00) {
        case 3:
            trial->mUnk_2f4 = 1;
            if (command->mUnk_02 == 3) {
                trial->mUnk_32c = 8;
                trial->mUnk_324 = command->mUnk_04;
            } else if (command->mUnk_02 == 79) {
                trial->mUnk_32c = 9;
                trial->mUnk_324 = 0;
            } else if (command->mUnk_02 == 4) {
                trial->mUnk_32c = 1;
                trial->mUnk_324 = 0;
            } else {
                trial->mUnk_32c = 0;
            }
            trial->mUnk_330 = 0;
            command++;
            break;

        case 4:
            if (command->mUnk_02 == 7) {
                trial->mUnk_330 = command->mUnk_04;
                trial->mUnk_332 = 0;
            } else if (command->mUnk_02 == 8) {
                trial->mUnk_330 = 0;
                trial->mUnk_332 = 1;
            } else if (command->mUnk_02 == 17) {
                trial->mUnk_330 = 0;
                trial->mUnk_332 = 0;
            }
            command++;
            break;

        case 5:
            trial->mUnk_336 = command->mUnk_04;
            command++;
            break;

        case 6:
            if (command->mUnk_02 == 9) {
                trial->mUnk_2ef = 1;
            } else if (command->mUnk_02 == 10) {
                trial->mUnk_2f0 = 1;
            } else if (command->mUnk_02 == 13) {
                trial->mUnk_010 = command->mUnk_04;
                trial->mUnk_2f1 = 1;
            } else if (command->mUnk_02 == 12) {
                trial->mUnk_2f1 = 1;
            }
            break;

        case 7:

        case 8:
            func_020a71a4(trial, command->mUnk_00, command->mUnk_02, command->mUnk_04, command->mUnk_08,
                          command->mUnk_0c);
            command++;
            break;

        case 10:
            command++;
            break;

        case 11:
            if (command->mUnk_02 == 16) {
                trial->mUnk_2eb = 1;
                trial->mUnk_2ec = 0;
                trial->mUnk_318->func_v31(command->mUnk_04 * 60);
                trial->mUnk_318->func_v27(0);
            } else if (command->mUnk_02 == 17) {
                trial->mUnk_2eb = 0;
                trial->mUnk_2ec = 0;
            } else if (command->mUnk_02 == 62) {
                trial->mUnk_2eb = 0;
                trial->mUnk_2ec = 1;
                trial->mUnk_318->func_v31(command->mUnk_04 * 60);
                trial->mUnk_318->func_v27(1);
            }
            command++;
            break;

        case 15:
            if (command->mUnk_02 == 16) {
                trial->mUnk_2ed = 1;
                value = command->mUnk_04;
                if (value <= 0) {
                    value =
                        *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[trial->mUnk_000] * 0x9f0 + 0x60d8));
                }
                func_02070884(data_020f4724, value);
                func_02070878(data_020f4724, value);
            } else if (command->mUnk_02 == 17) {
                trial->mUnk_2ed = 0;
            } else if (command->mUnk_02 == 91) {
                value = command->mUnk_04;
                if (value == 0) {
                    value = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0 + 0x60d8));
                }
                func_02070878(data_020f4724, value);
            } else if (command->mUnk_02 == 76) {
                value = command->mUnk_04;
                if (value == 0) {
                    value = *((u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[0] * 0x9f0 + 0x60d0));
                }
                func_02070884(data_020f4724, value);
            }
            command++;

        case 2:
            if (command->mUnk_02 != 21 && command->mUnk_02 != 9 && command->mUnk_02 != 10) {
                if (command->mUnk_02 == 22) {
                    ShowMessageWithArgs(6, command->mUnk_04, 0, 0, 0, 0);
                    map = trial->mUnk_318;
                    map->mUnk_1a1c = 3;
                    map->mUnk_1a20 = 30;
                    data_020f18c8->vfunc_43(trial->mUnk_000, 0);
                    data_020f18c8->vfunc_44(trial->mUnk_000, 0);
                } else if (command->mUnk_02 == 23) {
                    CloseMessageWindow(6);
                    map = trial->mUnk_318;
                    map->mUnk_1a1c = 1;
                    map->mUnk_1a20 = 30;
                    data_020f18c8->vfunc_43(trial->mUnk_000, 1);
                    data_020f18c8->vfunc_44(trial->mUnk_000, 1);
                }
            }
            command++;
            break;

        case 23:

        case 24:
            slot = command->mUnk_00 - 22;
            if (command->mUnk_02 == 66) {
                func_020a8df0(trial, trial->mUnk_318, slot);
            } else if (command->mUnk_02 == 67) {
                func_020a8d60(trial, trial->mUnk_318, slot, command->mUnk_04, command->mUnk_08, command->mUnk_0c);
            } else if (command->mUnk_02 == 68) {
                func_020a8d10(trial, trial->mUnk_318, slot);
            } else if (command->mUnk_02 == 69) {
                func_020a8cb4(trial, trial->mUnk_318, slot, command->mUnk_04);
            }
            command++;
            break;

        case 21:
            if (command->mUnk_02 == 17) {
                data_020f1878->mUnk_1c.mUnk_00 = 1;
                data_020f1878->mUnk_54.mUnk_00 = 1;
            } else if (command->mUnk_02 == 16) {
                input = data_020f1878;
                keys = &input->mUnk_1c;
                keys->mUnk_01 = (input->mUnk_1c.mUnk_00 = 0);
                input = data_020f1878;
                keys = &input->mUnk_54;
                enabledKeys = keys;
                keys->mUnk_01 = (enabledKeys->mUnk_00 = 0);
            } else if (command->mUnk_02 == 80) {
                data_020f1878->mUnk_1c.mUnk_01 = 1;
                data_020f1878->mUnk_54.mUnk_01 = 1;
            } else if (command->mUnk_02 == 60) {
                trial->mUnk_2e7 = 0;
                func_0200188c(data_020f1878, 0);
                input = data_020f1878;
                keys = &input->mUnk_1c;
                keys->mUnk_01 = (input->mUnk_1c.mUnk_00 = 0);
                input = data_020f1878;
                keys = &input->mUnk_54;
                offKeys = keys;
                keys->mUnk_01 = (offKeys->mUnk_00 = 0);
            } else if (command->mUnk_02 == 61) {
                trial->mUnk_2e7 = 1;
                trial->mUnk_2e8 = 1;
                func_0200188c(data_020f1878, 1);
                func_02001870(data_020f1878, command->mUnk_04);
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
            if (command->mUnk_02 == 77) {
                data_020f18c8->vfunc_84(command->mUnk_08, command->mUnk_0c);
            } else if (command->mUnk_02 == 78) {
                data_020f18c8->vfunc_85(command->mUnk_04);
            }
            command++;
            break;

        case 29:
            if (command->mUnk_02 == 79) {
                while ((command - 1)->mUnk_00 != 3) {
                    command--;
                }
            }
            break;

        case 31:
            if (command->mUnk_02 == 16) {
                trial->mUnk_318->func_v72(0);
            } else if (command->mUnk_02 == 17) {
                trial->mUnk_318->func_v72(1);
            }
            command++;
            break;

        case 32:
            if (command->mUnk_02 == 16) {
                trial->mUnk_318->func_v76(1);
            } else if (command->mUnk_02 == 17) {
                trial->mUnk_318->func_v76(0);
            }
            command++;
            break;
    }

    return command;
}

#pragma thumb off
