#pragma once

#include "types.h"
#include "code_020d0d28.h"
#include "code_020d1864.h"

typedef struct Unk020d1794 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 mUnk_02[2];
    /* 04 */ u16 *mUnk_04;
    /* 08 */ u8 mUnk_08[0x18];
    /* 20 */ u32 mUnk_20;
    /* 24 */ u8 mUnk_24[2];
    /* 26 */ u16 mUnk_26;
} Unk020d1794;

#ifdef __cplusplus
extern "C" {
#endif

s32 func_020d14e0(void);
s32 func_020d15cc(void);
s32 func_020d1650(u16 a, WirelessMessageCallback b, void *c);
s32 func_020d16ac(WirelessMessageCallback a);
s32 func_020d16f8(WirelessMessageCallback a, u16 c);
s32 func_020d1794(WirelessMessageCallback a, void *b, void *c, s32 d, u16 e);

#ifdef __cplusplus
}
#endif
