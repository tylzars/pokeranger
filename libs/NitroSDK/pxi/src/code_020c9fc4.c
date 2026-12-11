#include "code_020c9fc4.h"

u32 OS_RestoreInterrupts(u32 a);
extern PXIFifoCallback FifoRecvCallbackTable[32];
u32 OS_DisableInterrupts(void);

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
