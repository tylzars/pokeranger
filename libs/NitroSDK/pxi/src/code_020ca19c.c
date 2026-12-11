#include "code_020ca19c.h"

OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
void OS_SetIrqFunction(u32 intrBit, void (*function)(u32));
u32 OS_RestoreInterrupts(u32 a);
extern u16 FifoCtrlInit;
u32 OS_DisableInterrupts(void);
void PXIi_HandlerRecvFifoNotEmpty(void);
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);

void PXI_InitFifo(void) {
    u32 s;
    s32 i;
    s32 n;
    u32 k;
    s32 j;
    OSSystemWork *w = (OSSystemWork *) 0x027ffc00;

    s = OS_DisableInterrupts();
    if (FifoCtrlInit == 0) {
        FifoCtrlInit = 1;
        w->mPxiHandleChecker[0] = 0;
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
            n = 1000;
            while ((reg_PXI_SUBPINTF & 15) == k) {
                if (n <= 0) {
                    j = 0;
                    break;
                }
                n--;
            }
            j++;
        }
    }
    OS_RestoreInterrupts(s);
}

void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback)) {
    u32 s = OS_DisableInterrupts();
    OSSystemWork *w = (OSSystemWork *) 0x027ffc00;

    FifoRecvCallbackTable[fifotag] = (void (*)(u32, u32, u32)) callback;
    if (callback != 0) {
        w->mPxiHandleChecker[0] |= 1 << fifotag;
    } else {
        w->mPxiHandleChecker[0] &= ~(1 << fifotag);
    }
    OS_RestoreInterrupts(s);
}

s32 PXI_IsCallbackReady(s32 fifotag, s32 proc) {
    OSSystemWork *systemWork;

    systemWork = SYSTEM_WORK_PTR;
    return TEST_BIT(systemWork->mPxiHandleChecker[proc], fifotag);
}
