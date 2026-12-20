#pragma once

#include "types.h"
#include "code_020d0d28.h"
#include "code_020c6ad0.h"

typedef struct Unk020d0e58 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ u32 mUnk_04[0x3f];
} Unk020d0e58;
#ifdef __cplusplus
extern "C" {
#endif

WMArm9Buf *func_020d0e48(void);
s32 func_020d0e58(u32 id, u16 paramNum, ...);

#ifdef __cplusplus
}
#endif
extern OSMessageQueue data_020f92d0;
