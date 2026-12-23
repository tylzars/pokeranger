#include "Graphics/vblank_interrupt.h"
#include "registers.h"
#include "code_020c2078.h"
#include "code_020c5b4c.h"
#include "interrupt_control_9.h"
#include "Graphics/call_queue.h"

#pragma thumb off

void (*gVBlankCallback)();

void GetDivideResults(u32 *quotient, u32 *remainder) {
    while ((reg_CP_DIVCNT & 0x8000) != 0) {
    }
    *quotient = reg_CP_DIV_RESULT_L;
    while ((reg_CP_DIVCNT & 0x8000) != 0) {
    }
    *remainder = reg_CP_DIVREM_RESULT_L;
}

void NopAfterVBlankWait() {}

void NopAfterVBlankIntr() {}

void RunVBlankIntr() {
    if (gCallQueue != NULL) {
        FlushCallQueue(gCallQueue);
    }
    if (gVBlankCallback != NULL) {
        gVBlankCallback();
    } else {
        ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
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
