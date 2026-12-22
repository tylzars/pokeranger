#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 func_020cfc70(u32 a, u32 b, u32 c, void (*d)(void *), void *e, u32 f, u32 g, u32 h, u32 i);
void func_020cfd64(void *a);
void *func_020cfef8(void);
u32 func_020cff04(void);
void func_020cff10(void);

#ifdef __cplusplus
}
#endif

typedef struct Unk020f90a0 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u8 mUnk_0c[0x14];
    /* 20 */ u32 mUnk_20[0x80];
} Unk020f90a0;

extern Unk020f90a0 data_020f90a0;
