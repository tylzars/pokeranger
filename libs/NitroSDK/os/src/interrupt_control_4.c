#include "interrupt_control_4.h"
#include "code_020c5b4c.h"

static u16 OSi_IrqCallbackInfoIndex[8] = {8, 9, 10, 11, 3, 4, 5, 6};

OSIrqCallbackInfo OSi_IrqCallbackInfo[8];

void OSi_IrqCallback(int index) {
    void (*callback)(u32);
    u32 irqMask;
    u32 *dtcmWords;
    irqMask = 1 << OSi_IrqCallbackInfoIndex[index];
    callback = OSi_IrqCallbackInfo[index].mFunc;
    OSi_IrqCallbackInfo[index].mFunc = 0;
    if (callback != 0) {
        callback(OSi_IrqCallbackInfo[index].mArg);
    }
    dtcmWords = (u32 *) data_027c0000 + 0xc00;
    dtcmWords[0x3fe] |= irqMask;
    if (OSi_IrqCallbackInfo[index].mEnable == 0) {
        OS_DisableIrqMask(irqMask);
    }
}
