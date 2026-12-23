#include "main/code_020a8684.h"

#pragma thumb on

void SkipTrialMapSetup(Trial *trial) {
    TrialCommand *command;
    trial->mHasMap = FALSE;
    command = trial->mCommands;
    while (command->mKind != 3) {
        command++;
    }
    trial->mNextCommand = command;
}
