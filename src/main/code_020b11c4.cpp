#include "main/code_020b11c4.h"
#include "registers.h"

#pragma thumb off

void func_020b11e8(u32 a, u32 b) {
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = a;
    reg_CP_DIV_DENOM = b;
}

s32 func_020b11c4() {
    while (reg_CP_DIVCNT & 0x8000) {
    }
    return reg_CP_DIV_RESULT_L;
}
