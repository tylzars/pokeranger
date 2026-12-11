#include "dma_callback_idle_and_fifo_recv.h"

extern OSIrqCallbackInfo OSi_IrqCallbackInfo[];
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);

void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg) {
    u32 d;
    u32 e;
    s32 f;
    OSIrqCallbackInfo *g;
    OSIrqCallbackInfo *h;
    h = OSi_IrqCallbackInfo;
    h += dmaNo;
    g = &OSi_IrqCallbackInfo[dmaNo];
    e = dmaNo;
    e += 8;
    h->mFunc = callback;
    OSi_IrqCallbackInfo[dmaNo].mArg = arg;
    f = OS_EnableIrqMask(1 << e);
    d = f;
    OSi_IrqCallbackInfo[dmaNo].mEnable = d & 1 << e;
}
