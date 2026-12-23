#include "interrupt_callbacks_and_enable_mask.h"

void ClearThreadWakeBits(void) {
    *OFFSET_PTR(u16, &OSi_IrqThreadQueue, 0) = 0;
}

void OS_SetIrqFunction(OSIrqMask intrBit, void (*function)(u32)) {
    s32 i;
    OSIrqCallbackInfo *info;

    for (i = 0; i < 22; i++, intrBit >>= 1) {
        if ((intrBit & 1) != 0) {
            info = 0;
            if (i >= 8 && i <= 11) {
                info = &OSi_IrqCallbackInfo[i - 8];
            } else if (i >= 3 && i <= 6) {
                info = &OSi_IrqCallbackInfo[i + 1];
            } else {
                ((void (**)(u32)) OS_IRQTable)[i] = function;
            }
            if (info != 0) {
                info->mFunc = function;
                info->mArg = 0;
                info->mEnable = 1;
            }
        }
    }
}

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

void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg) {
    (OSi_IrqCallbackInfo + 4)[timerNo].mFunc = callback;
    (OSi_IrqCallbackInfo + 4)[timerNo].mArg = arg;
    OS_EnableIrqMask(1 << (timerNo + 3));
    (OSi_IrqCallbackInfo + 4)[timerNo].mEnable = 1;
}

// Writes the interrupt enable mask with interrupts off and returns the previous mask.
OSIrqMask OS_SetIrqMask(OSIrqMask intr) {
    u16 savedMasterEnable;
    OSIrqMask prev;

    savedMasterEnable = reg_OS_IME;
    reg_OS_IME = 0;
    prev = reg_OS_IE;
    reg_OS_IE = intr;
    reg_OS_IME;
    reg_OS_IME = savedMasterEnable;
    return prev;
}

// Sets the bits of intr in the interrupt enable mask and returns the previous mask.
OSIrqMask OS_EnableIrqMask(OSIrqMask intr) {
    u16 savedMasterEnable;
    OSIrqMask prev;

    savedMasterEnable = reg_OS_IME;
    reg_OS_IME = 0;
    prev = reg_OS_IE;
    reg_OS_IE = prev | intr;
    reg_OS_IME;
    reg_OS_IME = savedMasterEnable;
    return prev;
}

// Clears the bits of intr in the interrupt enable mask and returns the previous mask.
OSIrqMask OS_DisableIrqMask(OSIrqMask intr) {
    u16 savedMasterEnable;
    OSIrqMask prev;

    savedMasterEnable = reg_OS_IME;
    reg_OS_IME = 0;
    prev = reg_OS_IE;
    reg_OS_IE = prev & ~intr;
    reg_OS_IME;
    reg_OS_IME = savedMasterEnable;
    return prev;
}

// Writes the interrupt request flags with interrupts off and returns the previous flags.
OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr) {
    u16 savedMasterEnable;
    OSIrqMask prev;

    savedMasterEnable = reg_OS_IME;
    reg_OS_IME = 0;
    prev = reg_OS_IF;
    reg_OS_IF = intr;
    reg_OS_IME;
    reg_OS_IME = savedMasterEnable;
    return prev;
}

void NopOsIrq(void) {}

static u16 OSi_IrqCallbackInfoIndex[8] = {8, 9, 10, 11, 3, 4, 5, 6};

OSIrqCallbackInfo OSi_IrqCallbackInfo[8];

void OSi_IrqCallback(int index) {
    void (*callback)(u32);
    u32 irqMask;
    irqMask = 1 << OSi_IrqCallbackInfoIndex[index];
    callback = OSi_IrqCallbackInfo[index].mFunc;
    OSi_IrqCallbackInfo[index].mFunc = 0;
    if (callback != 0) {
        callback(OSi_IrqCallbackInfo[index].mArg);
    }
    IRQ_CHECK_FLAGS |= irqMask;
    if (OSi_IrqCallbackInfo[index].mEnable == 0) {
        OS_DisableIrqMask(irqMask);
    }
}

void IrqDma0(void) {
    OSi_IrqCallback(0);
}

void OSi_IrqDma1(void) {
    OSi_IrqCallback(1);
}

void OSi_IrqDma2(void) {
    OSi_IrqCallback(2);
}

void OSi_IrqDma3(void) {
    OSi_IrqCallback(3);
}

void OSi_IrqTimer0(void) {
    OSi_IrqCallback(4);
}

void OSi_IrqTimer1(void) {
    OSi_IrqCallback(5);
}

void OSi_IrqTimer2(void) {
    OSi_IrqCallback(6);
}

void OSi_IrqTimer3(void) {
    OSi_IrqCallback(7);
}
