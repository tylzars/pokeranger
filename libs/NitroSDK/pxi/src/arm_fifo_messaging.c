#include "arm_fifo_messaging.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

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
