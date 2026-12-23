#include "arm_fifo_messaging.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "interrupt_and_copy_declarations.h"
#include "console_type_detection.h"

static u16 FifoCtrlInit;

void (*FifoRecvCallbackTable[32])(u32 a, u32 b, u32 c);

void PXI_InitFifo(void) {
    u32 enabled;
    s32 i;
    s32 pollsRemaining;
    u32 k;
    s32 j;
    OSSystemWork *systemWork = SYSTEM_WORK_PTR;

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
    OSSystemWork *systemWork = SYSTEM_WORK_PTR;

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

// Packs fifotag (5 bits), err (1 bit) and data (26 bits) into one word and writes it to the send FIFO.
// Returns -1 when the FIFO error flag is set (cleared here), -2 when the send FIFO is full, 0 on success.
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err) {
    PxiWord message;
    u32 enabled;

    message.mTag = fifotag;
    message.mErr = err;
    message.mData = data;
    if (reg_PXI_SUBP_FIFO_CNT & 0x4000) {
        reg_PXI_SUBP_FIFO_CNT |= 0xc000;
        return -1;
    }
    enabled = OS_DisableInterrupts();
    if (reg_PXI_SUBP_FIFO_CNT & 2) {
        OS_RestoreInterrupts(enabled);
        return -2;
    }
    reg_PXI_SEND_FIFO = message.mWhole;
    OS_RestoreInterrupts(enabled);
    return 0;
}

extern PXIFifoCallback FifoRecvCallbackTable[32];

// Receive interrupt handler: reads words from the receive FIFO until it is empty and calls the callback of each
// word's tag; a word with no callback and err clear is sent back with err set.
void PXIi_HandlerRecvFifoNotEmpty(void) {
    PxiWord message;
    s32 result;
    u32 enabled;
    PXIFifoCallback callback;

    for (;;) {
        if (reg_PXI_SUBP_FIFO_CNT & 0x4000) {
            reg_PXI_SUBP_FIFO_CNT |= 0xc000;
            result = -3;
        } else {
            enabled = OS_DisableInterrupts();
            if (reg_PXI_SUBP_FIFO_CNT & 0x100) {
                OS_RestoreInterrupts(enabled);
                result = -4;
            } else {
                message.mWhole = reg_PXI_RECV_FIFO;
                OS_RestoreInterrupts(enabled);
                result = 0;
            }
        }
        if (result == -4) {
            return;
        }
        if (result == -3) {
            continue;
        }
        if (message.mTag == 0) {
            continue;
        }
        callback = FifoRecvCallbackTable[message.mTag];
        if (callback != 0) {
            callback(message.mTag, message.mData, message.mErr);
            continue;
        }
        if (message.mErr == 0) {
            message.mErr = 1;
            if (reg_PXI_SUBP_FIFO_CNT & 0x4000) {
                reg_PXI_SUBP_FIFO_CNT |= 0xc000;
                continue;
            }
            enabled = OS_DisableInterrupts();
            if (reg_PXI_SUBP_FIFO_CNT & 2) {
                OS_RestoreInterrupts(enabled);
            } else {
                reg_PXI_SEND_FIFO = message.mWhole;
                OS_RestoreInterrupts(enabled);
            }
        }
    }
}
