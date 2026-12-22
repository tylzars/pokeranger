#pragma once

#include "registers.h"
#include "types.h"
#include "interrupt_control_4.h"
#include "code_020c6950.h"

// Test, set or clear bit n of v.
#define TEST_BIT(v, n) (((1 << (n)) & (v)) != 0)

extern void (*FifoRecvCallbackTable[32])(u32 a, u32 b, u32 c);

#ifdef __cplusplus
extern "C" {
#endif

s32 PXI_IsCallbackReady(s32 fifotag, s32 proc);
void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback));
void PXI_InitFifo(void);

#ifdef __cplusplus
}
#endif
