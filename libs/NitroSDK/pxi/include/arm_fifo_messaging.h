#pragma once

#include "registers.h"
#include "types.h"

// The word sent through the FIFO: tag, err flag and data.
typedef union PxiWord {
    struct {
        /* 00 */ u32 mTag : 5;
        /* 00 */ u32 mErr : 1;
        /* 00 */ u32 mData : 26;
    };
    u32 mWhole;
} PxiWord;

#ifdef __cplusplus
extern "C" {
#endif

s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);

#ifdef __cplusplus
}
#endif
