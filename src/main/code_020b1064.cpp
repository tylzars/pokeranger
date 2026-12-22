#include "main/code_020b1064.h"
#include "registers.h"
#include "code_020c2078.h"
#include "code_020c5b4c.h"
#include "interrupt_control_9.h"
#include "main/code_020b6508.h"

#pragma thumb off

void (*gVBlankCallback)();

void func_020b117c(u32 *quotient, u32 *remainder) {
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
    if (data_020f5008 != NULL) {
        FlushCallQueue(data_020f5008);
    }
    if (gVBlankCallback != NULL) {
        gVBlankCallback();
    } else {
        ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
    }
    NopAfterVBlankIntr();
}

void func_020b10c0(void *unused) {
    gVBlankCallback = NULL;
    OS_SetIrqFunction(1, (void (*)(u32)) RunVBlankIntr);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
    u16 c = reg_OS_IME;
    reg_OS_IME = 1;
    OS_EnableInterrupts();
}

void func_020b1074(u32 mask, void (*handler)()) {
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
