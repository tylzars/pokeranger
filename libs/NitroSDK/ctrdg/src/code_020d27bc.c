#include "code_020d27bc.h"
#include "code_020d2858.h"
#include "code_020c80ec.h"

void PulledOutCallback(u32 tag, u32 data) {
    s32 shouldTerminate;

    if ((data & 0x3f) == 17) {
        shouldTerminate = 0;
        if (gCartridgePulledOutCallback != 0) {
            shouldTerminate = gCartridgePulledOutCallback();
        }
        if (shouldTerminate != 0) {
            CTRDG_TerminateForPulledOut();
        }
    } else {
        OS_Terminate();
    }
}
