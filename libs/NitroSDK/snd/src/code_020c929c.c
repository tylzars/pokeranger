#include "code_020c929c.h"
#include "sound_command_requests.h"
#include "code_020c931c.h"
#include "callees_020ca000.h"

s32 CountFreeCommand(void) {
    u32 enabled = OS_DisableInterrupts();
    s32 count = 0;
    SNDCommand *command;

    for (command = sFreeList; command != 0; command = command->mNext) {
        count++;
    }
    OS_RestoreInterrupts(enabled);
    return count;
}

s32 CountReservedCommand(void) {
    u32 enabled = OS_DisableInterrupts();
    s32 count = 0;
    SNDCommand *command;

    for (command = sReserveList; command != 0; command = command->mNext) {
        count++;
    }
    OS_RestoreInterrupts(enabled);
    return count;
}
