#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk020b3bccA {
    /* 00 */ u16 mUnk_00_0 : 7;
    /* 00 */ u16 mUnk_00_7 : 4;
    /* 00 */ u16 mUnk_00_11 : 5;
};

struct Unk020b3bccB {
    /* 00 */ u32 mUnk_00_0 : 6;
    /* 00 */ u32 mUnk_00_6 : 6;
    /* 00 */ u32 mUnk_00_12 : 4;
    /* 00 */ u32 mUnk_00_16 : 5;
};

struct Unk020b3d7c {
    /* 00 */ s8 mUnk_00;
    /* 01 */ u8 pad_01[0x1b];
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk020b3b5c {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ u8 mUnk_08[4];
    /* 0c */ u32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ Unk020b3bccB mUnk_14;
    /* 18 */ Unk020b3bccA mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ Unk020b3d7c mUnk_20[1];
};

struct Unk020b3c88 {
    /* 00 */ u8 pad_00[0x40];
    /* 40 */ u8 mUnk_40[0xc];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
};

struct Unk020b3d58 {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ u8 mUnk_10;
};

struct Unk020b4058 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u32 mUnk_10;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
};

struct Unk020b4408 {
    /* 00 */ Unk020b3d7c *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 mUnk_0a;
};

extern u32 data_020f4fe0;

extern "C" {
u32 GetCRC16(u32 a, void *b, u32 c);
s32 func_020cf220(s32 *a, s32 *b);
}

u32 func_020b3c74(void *a);
u8 func_020b3bcc(void *a, Unk020b3bccA *b, Unk020b3bccB *c);
s32 func_020b3b5c(Unk020b4178 *a);
void func_020b3c88(Unk020b4178 *a, Unk020b3d7c *b, void *c, s32 d, s32 e, u8 f, ...);
s32 func_020b3d04(Unk020b4178 *a, Unk020b3d7c *b, u8 *c, s32 d, ...);
void func_020b3d58(void *a, ...);
s32 func_020b3d7c(Unk020b4178 *a, Unk020b3d7c *b, void *c, Unk020b4058 *d, ...);
void func_020b3f44(Unk020b4178 *a, Unk020b3d7c *b, s32 c, ...);
s32 func_020b3f84(Unk020b4178 *a, Unk020b3d7c *b, Unk020b4058 *c, void *d, s32 e, s32 f, ...);
s32 func_020b4058(Unk020b4178 *a, Unk020b3d7c *b, Unk020b4058 *c, u32 *d, s32 e, ...);
s32 func_020b40bc(Unk020b4178 *a, s32 b, s32 c, void *d, ...);
s32 func_020b40e8(Unk020b4178 *a, Unk020b3d7c *b, void *e, s32 f, ...);
s32 func_020b4130(Unk020b4178 *a, Unk020b3d7c *b);
s32 func_020b4178(Unk020b4178 *a, s32 f, ...);
u8 func_020b41fc(Unk020b4178 *a, u16 d, u32 e, void *f, ...);
s32 func_020b4224(Unk020b4408 *a, const char *b, void *c, u32 d, s32 e, u16 f, u8 g, ...);
s32 func_020b4284(Unk020b4408 *a);
s32 func_020b42b4(Unk020b4408 *a, void *c, ...);
s32 func_020b42e8(Unk020b4408 *a, void *d, ...);
s32 func_020b4334(Unk020b4408 *a, void *d, u8 e, ...);
s32 func_020b4384(Unk020b4408 *a, void *e, ...);
s32 func_020b43c8(Unk020b4408 *a);
u32 func_020b43f4(Unk020b4408 *a);
s32 func_020b4408(Unk020b4408 *a, const char *b, ...);
s32 func_020b4434(Unk020b4408 *a);
Unk020b4408 *func_020b4448(Unk020b4408 *a, const char *b);
Unk020b4408 *func_020b446c(Unk020b4408 *a);
