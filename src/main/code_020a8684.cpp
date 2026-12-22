#include "main/code_020a8684.h"

#pragma thumb on

void SkipTrialMapSetup(UnkStruct_020a7828 *trial) {
    Unk020a7828C *command;
    trial->mUnk_2ea = FALSE;
    command = trial->mUnk_014;
    while (command->mUnk_00 != 3) {
        command++;
    }
    trial->mUnk_018 = command;
}
