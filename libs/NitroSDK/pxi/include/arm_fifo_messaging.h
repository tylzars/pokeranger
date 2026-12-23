#pragma once

#include "types.h"
#include "registers.h"
#include "archive_register_load_and_command_queue.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "console_type_detection.h"

// The word sent through the FIFO: tag, err flag and data.
typedef union PxiWord {
    struct {
        /* 00 */ u32 mTag : 5;
        /* 00 */ u32 mErr : 1;
        /* 00 */ u32 mData : 26;
    };
    u32 mWhole;
} PxiWord;

// callbacks declare fewer or different parameter types.
typedef void (*PXIFifoCallback)();

// Test, set or clear bit n of v.
#define TEST_BIT(v, n) (((1 << (n)) & (v)) != 0)

#ifdef __cplusplus
extern "C" {
#endif

s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);
void PXIi_HandlerRecvFifoNotEmpty(void);
extern void (*FifoRecvCallbackTable[32])(u32 a, u32 b, u32 c);
s32 PXI_IsCallbackReady(s32 fifotag, s32 proc);
void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback));
void PXI_InitFifo(void);

#ifdef __cplusplus
}
#endif
