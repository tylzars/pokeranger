#include "Graphics/vblank_interrupt.h"
#include "registers.h"
#include "vertical_and_horizontal_blank_interrupts.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "Graphics/call_queue.h"

#pragma thumb off

void (*gVBlankCallback)();

void NopAfterVBlankWait() {}

void NopAfterVBlankIntr() {}

void RunVBlankIntr() {
    if (gCallQueue != NULL) {
        FlushCallQueue(gCallQueue);
    }
    if (gVBlankCallback != NULL) {
        gVBlankCallback();
    } else {
        IRQ_CHECK_FLAGS |= 1;
    }
    NopAfterVBlankIntr();
}

void InitVBlankIntr(s32 *unused) {
    gVBlankCallback = NULL;
    OS_SetIrqFunction(1, (void (*)(u32)) RunVBlankIntr);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
    u16 ime = reg_OS_IME;
    reg_OS_IME = 1;
    OS_EnableInterrupts();
}

void SetIntrHandler(u32 mask, void (*handler)()) {
    if ((mask & 1) != 0) {
        gVBlankCallback = handler;
        OS_SetIrqFunction(mask | 1, (void (*)(u32)) RunVBlankIntr);
        mask &= ~1;
    }
    OS_SetIrqFunction(mask, (void (*)(u32)) handler);
}

OSIrqMask EnableIntrWithVBlank(OSIrqMask mask) {
    return OS_EnableIrqMask(mask | 1);
}
