#include "card_removal_handling.h"
#include "code_020ca19c.h"
#include "code_020d0824.h"
#include "code_020c9fb8.h"
#include "code_020c80ec.h"

static CARDPulledOutCallback gRemovalCallback;
static u32 gRemovalSeen;

// Installs CARDi_PulledOutCallback on tag 14 and clears the user callback.
void CARD_InitPulledOutCallback(void) {
    InitFifoLink();
    PXI_SetFifoRecvCallback(14, CARDi_PulledOutCallback);
    gRemovalCallback = 0;
}

// Tag 14 callback: on the pulled-out command sets gRemovalSeen, calls the user callback and ends the program when there
// is none or it returns non-zero. Any other command ends in OS_Terminate.
void CARDi_PulledOutCallback(u32 tag, u32 data) {
    u32 terminate;
    CARDPulledOutCallback callback;

    if ((data & 0x3F) == 0x11) {
        callback = gRemovalCallback;
        gRemovalSeen = 1;
        terminate = 1;
        if (callback != 0) {
            terminate = callback();
        }
        if (terminate != 0) {
            CARD_TerminateForPulledOut();
        }
    } else {
        OS_Terminate();
    }
}
