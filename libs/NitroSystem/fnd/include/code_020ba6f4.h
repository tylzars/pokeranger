#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Unk020ba6f4 {
    /* 0x00 */ u32 *mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
} Unk020ba6f4;

typedef struct Unk020ba6f4C {
    /* 0x00 */ s32 (*mUnk_00)(struct Unk020ba6f4C *, s32, s32);
} Unk020ba6f4C;

typedef struct Unk020ba6f4B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ Unk020ba6f4 mUnk_04[13];
    /* 0x108 */ u32 mUnk_108;
    /* 0x10c */ Unk020ba6f4C *mUnk_10c;
} Unk020ba6f4B;

void func_020ba6f4(u32 *a, u32 *b, s32 c, u32 *d, s32 e);
s32 func_020ba818(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4B *d);
s32 func_020ba918(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c);
s32 func_020baa5c(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c);
s32 func_020babc0(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c);
s32 func_020bacdc(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c);

s32 func_020bbaa4(Unk020ba6f4 *a, Unk020ba6f4 *b);
s32 func_020bbc88(Unk020ba6f4 *a, s32 b);
s32 func_020bbd30(Unk020ba6f4 *a, Unk020ba6f4 *b);
Unk020ba6f4 *func_020bbdc8(Unk020ba6f4 *a, s32 b);
void func_020bbf4c(Unk020ba6f4 *a);
u32 func_020bb374(u32 *a, u32 *b, u32 *c, s32 d);
u32 func_020bb618(u32 *a, u32 *b, s32 c, u32 d);
u32 func_020bb7b8(u32 *a, u32 *b, s32 c, u32 d);

#ifdef __cplusplus
}
#endif
