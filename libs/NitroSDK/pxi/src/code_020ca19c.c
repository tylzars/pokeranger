#include "code_020ca19c.h"
#include "code_020c5b4c.h"
#include "interrupt_control_9.h"
#include "callees_020ca000.h"
#include "code_020c9fc4.h"

static u16 FifoCtrlInit;

void (*FifoRecvCallbackTable[32])(u32 a, u32 b, u32 c);

void PXI_InitFifo(void) {
    u32 enabled;
    s32 i;
    s32 pollsRemaining;
    u32 k;
    s32 j;
    OSSystemWork *systemWork = (OSSystemWork *) 0x027ffc00;

    enabled = OS_DisableInterrupts();
    if (FifoCtrlInit == 0) {
        FifoCtrlInit = 1;
        systemWork->mPxiHandleChecker[0] = 0;
        for (i = 0; i < 32; i++) {
            FifoRecvCallbackTable[i] = 0;
        }
        reg_PXI_SUBP_FIFO_CNT = 0xc408;
        OS_ResetRequestIrqMask(0x40000);
        OS_SetIrqFunction(0x40000, (void (*)(u32))PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(0x40000);
        j = 0;
        for (;;) {
            k = reg_PXI_SUBPINTF & 15;
            reg_PXI_SUBPINTF = k << 8;
            if (k == 0 && j > 4) {
                break;
            }
            pollsRemaining = 1000;
            while ((reg_PXI_SUBPINTF & 15) == k) {
                if (pollsRemaining <= 0) {
                    j = 0;
                    break;
                }
                pollsRemaining--;
            }
            j++;
        }
    }
    OS_RestoreInterrupts(enabled);
}

void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback)) {
    u32 enabled = OS_DisableInterrupts();
    OSSystemWork *systemWork = (OSSystemWork *) 0x027ffc00;

    FifoRecvCallbackTable[fifotag] = (void (*)(u32, u32, u32)) callback;
    if (callback != 0) {
        systemWork->mPxiHandleChecker[0] |= 1 << fifotag;
    } else {
        systemWork->mPxiHandleChecker[0] &= ~(1 << fifotag);
    }
    OS_RestoreInterrupts(enabled);
}

s32 PXI_IsCallbackReady(s32 fifotag, s32 proc) {
    OSSystemWork *systemWork;

    systemWork = SYSTEM_WORK_PTR;
    return TEST_BIT(systemWork->mPxiHandleChecker[proc], fifotag);
}
