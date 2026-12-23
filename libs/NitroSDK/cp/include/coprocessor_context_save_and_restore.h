#pragma once

#include "types.h"
#include "registers.h"

// The saved coprocessor state: divider operands and mode, square root operand and mode.
typedef struct CPContext {
    /* 00 */ u64 mDivNumer;
    /* 08 */ u64 mDivDenom;
    /* 10 */ u64 mSqrt;
    /* 18 */ u16 mDivMode;
    /* 1a */ u16 mSqrtMode;
} CPContext;

#define reg_CP_DIVREM_RESULT_L (*(vu32 *) 0x040002a8)
#define reg_CP_SQRT_PARAM_L (*(vu32 *) 0x040002b8)

#ifdef __cplusplus
extern "C" {
#endif

void CPi_RestoreContext(const CPContext *context);
void CP_SaveContext(CPContext *context);

#ifdef __cplusplus
}
#endif
