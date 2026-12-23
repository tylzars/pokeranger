#include "dma_callback_idle_and_fifo_recv.h"
#include "code_020c5b4c.h"
#include "interrupt_control_4.h"

void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg) {
    u32 savedMask;
    u32 irqNo;
    s32 prevMask;
    OSIrqCallbackInfo *unused;
    OSIrqCallbackInfo *info;
    info = OSi_IrqCallbackInfo;
    info += dmaNo;
    unused = &OSi_IrqCallbackInfo[dmaNo];
    irqNo = dmaNo;
    irqNo += 8;
    info->mFunc = callback;
    OSi_IrqCallbackInfo[dmaNo].mArg = arg;
    prevMask = OS_EnableIrqMask(1 << irqNo);
    savedMask = prevMask;
    OSi_IrqCallbackInfo[dmaNo].mEnable = savedMask & 1 << irqNo;
}
