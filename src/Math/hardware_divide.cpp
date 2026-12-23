#include "Math/hardware_divide.h"
#include "registers.h"

#pragma thumb off

void StartDivide(u32 numerator, u32 denominator) {
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = numerator;
    reg_CP_DIV_DENOM = denominator;
}

s32 GetDivideQuotient() {
    while (reg_CP_DIVCNT & 0x8000) {
    }
    return reg_CP_DIV_RESULT_L;
}
