#pragma once

#include "types.h"

struct Unk020b3b5c;
struct Unk020b3d7c;
struct Unk020b4058;
struct Unk020b4178;

struct Unk02001c50B {
    /* 00 */ char mUnk_00[8];
    /* 08 */ char mUnk_08[4];
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

extern char data_020f1124[8];
extern char data_020f1130[4];

typedef struct Unk020f4fd8 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ void (*mUnk_08)(void *, ...);
    /* 0c */ void *mUnk_0c;
} Unk020f4fd8;

void func_020b2c1c(Unk020f4fd8 *a, s32 b, void *c, s32 d, void (*e)(void *, ...), void *f, ...);
s32 func_020b2cc4(Unk020f4fd8 *a, s32 b, void *c, s32 d, ...);
u8 func_020b2d58(Unk020f4fd8 *a, s32 b, void *c, s32 d, ...);
void func_020b2dec(Unk020f4fd8 *a, u32 b);
void func_020b2e10(Unk020f4fd8 *a);
Unk020f4fd8 *func_020b2e34(Unk020f4fd8 *a);
void func_020b2e54(void *a);
void *func_020b2e8c(void *a, void *b, const char *c, u32 d, ...);
s32 func_020b2ed4(Unk020b4178 *a);
s32 func_020b2f34(Unk020b4178 *a, Unk020b3d7c *b, s32 c, u8 d, ...);
s32 func_020b2f98(Unk020b4178 *a, s32 b, ...);
u32 func_020b2fbc(Unk020b4178 *a, u32 b, ...);
Unk020b3d7c *func_020b3040(Unk020b4178 *a, ...);
Unk020b3b5c *func_020b3058(Unk020b4178 *a);
u32 func_020b3080(Unk020b4178 *a, Unk020b3b5c *b, ...);
u32 func_020b30ac(void *a, u32 b, ...);
s32 func_020b30e8(Unk020b4178 *a, Unk020b3b5c *b, ...);
Unk020b3d7c *func_020b310c(Unk020b4178 *a, const char *b, ...);
s32 func_020b3150(Unk020b4178 *a, Unk020b3d7c *b, ...);
s32 func_020b31a8(Unk020b4178 *a, const char *b, u32 c, void *d, u32 e, u16 f, u8 g, Unk020b4058 *h, ...);
Unk020b3d7c *func_020b3318(Unk020b4178 *a, ...);
s32 func_020b3354(Unk020b4178 *a);
void func_020b33d4(void *a, Unk020b3d7c *b);
s32 func_020b33e8(Unk020b4178 *a, Unk02001c50B *b);
Unk020b4178 *func_020b34a8(Unk020b4178 *a);
Unk020b4178 *func_020b34c8(Unk020b4178 *a);
u32 func_020b3504(void *a, u32 b, u32 c, void *d, ...);
u32 func_020b3560(void *a, Unk020b4058 *b, ...);
void func_020b35b8(Unk020b4178 *a, Unk020b3b5c *b);
void func_020b35f0(void *a, u32 b, u32 c, u32 *d, ...);
s32 func_020b3648(Unk020b4178 *a, Unk020b3d7c *b, void *c, ...);
s32 func_020b3674(Unk020b4178 *a, Unk020b3d7c *b, void *c, u8 d, u8 e, Unk020b4058 *f, ...);
s32 func_020b37e4(Unk020b4178 *a, Unk020b3d7c *b, u32 *c, u32 *d, u32 *e, ...);
void func_020b3888(Unk020b4178 *a, Unk020b3d7c *b, void *c, u32 d, u32 e, u8 f, ...);

typedef struct Unk020b392c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
} Unk020b392c;

struct Unk020b4178 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ Unk020b3b5c *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ char mUnk_0c[8];
    /* 14 */ u8 pad_14[0x18];
    /* 2c */ char mUnk_2c[4];
    /* 30 */ u8 pad_30[0xc];
    /* 3c */ u8 mUnk_3c;
    /* 3d */ u8 mUnk_3d;
    /* 3e */ u8 pad_3e[0x2];
    /* 40 */ Unk020b392c mUnk_40;
};

void func_020b392c(Unk020b392c *a);
void func_020b3974(Unk020b392c *a, ...);
s32 func_020b3998(Unk020b392c *a, ...);
s32 func_020b39d4(Unk020b4178 *a, Unk020b3d7c *b, void *c, u32 d, u32 e, ...);
s32 func_020b3a50(Unk020b4178 *a, u32 b, u32 c, u32 d, u32 e, u32 *f, u16 g, Unk020b4058 *h, ...);
s32 func_020b3afc(Unk020b4178 *a);

extern Unk020f4fd8 *data_020f4fd8;
extern Unk020b4178 *data_020f4fdc;
