#pragma once

#include "types.h"
#include "code_020d0d28.h"
#include "code_020d1864.h"

typedef struct Unk020d18ac {
    /* 00 */ void *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08[6];
} Unk020d18ac;

typedef struct Unk020d18acB {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ void *mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 mUnk_0a[6];
} Unk020d18acB;

#ifdef __cplusplus
extern "C" {
#endif

s32 func_020d18ac(WirelessMessageCallback a, void *b);
s32 func_020d19b0(WirelessMessageCallback a);
s32 func_020d19c0(WirelessMessageCallback a, s32 c);

#ifdef __cplusplus
}
#endif
