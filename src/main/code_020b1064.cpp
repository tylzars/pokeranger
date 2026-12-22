#include "main/code_020b1064.h"
#include "registers.h"
#include "code_020c2078.h"
#include "code_020c5b4c.h"
#include "interrupt_control_9.h"
#include "main/code_020b6508.h"

#pragma thumb off

void (*data_020f4fd4)();

void func_020b117c(u32 *a, u32 *b) {
    while ((reg_CP_DIVCNT & 0x8000) != 0) {
    }
    *a = reg_CP_DIV_RESULT_L;
    while ((reg_CP_DIVCNT & 0x8000) != 0) {
    }
    *b = reg_CP_DIVREM_RESULT_L;
}

void func_020b1178() {}

void func_020b1174() {}

void func_020b1118() {
    if (data_020f5008 != 0) {
        func_020b6524(data_020f5008);
    }
    if (data_020f4fd4 != 0) {
        data_020f4fd4();
    } else {
        ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
    }
    func_020b1174();
}

void func_020b10c0(void *a) {
    data_020f4fd4 = 0;
    OS_SetIrqFunction(1, (void (*)(u32)) func_020b1118);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
    u16 c = reg_OS_IME;
    reg_OS_IME = 1;
    OS_EnableInterrupts();
}

void func_020b1074(u32 a, void (*b)()) {
    if ((a & 1) != 0) {
        data_020f4fd4 = b;
        OS_SetIrqFunction(a | 1, (void (*)(u32)) func_020b1118);
        a &= ~1;
    }
    OS_SetIrqFunction(a, (void (*)(u32)) b);
}

OSIrqMask func_020b1064(OSIrqMask a) {
    return OS_EnableIrqMask(a | 1);
}
