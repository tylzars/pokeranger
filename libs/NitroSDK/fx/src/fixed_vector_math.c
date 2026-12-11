#include "fixed_vector_math.h"

// Integer division on the divider.
s32 FX_DivS32(s32 numer, s32 denom) {
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = numer;
    reg_CP_DIV_DENOM = (u32) denom;
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    return reg_CP_DIV_RESULT_L;
}
