#pragma once

#include "types.h"
#include "main/code_020b2c1c.h"

struct Unk02001af4;
struct Unk020f18ac;

// Declared here until the code that defines them is added.
extern char data_020e4204[];

extern char data_020e41ec[];
extern char data_020e41f8[];

extern "C" void DC_FlushRange(const void *a, u32 b);
s32 func_02001afc(Unk02001af4 *a);
u32 func_02001b18(Unk02001af4 *a);
s32 func_02001b1c(Unk02001af4 *a);
s32 func_02001b34(Unk02001af4 *a);
s32 func_02001b50(Unk02001af4 *a);
s32 func_02001b68(Unk02001af4 *a);
s32 func_02001b84(Unk02001af4 *a);
u32 func_02001ba4(Unk02001af4 *a);

typedef struct Unk02001bbcB {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ char mUnk_0c[0x1c];
} Unk02001bbcB;

typedef struct Unk020f187c {
    Unk020f187c();
    ~Unk020f187c();

    /* 00 */ Unk02001bbcB mUnk_00[3];
    /* 78 */ s32 mUnk_78;
    /* 7c */ Unk020b4178 mUnk_7c;
} Unk020f187c;

Unk02001bbcB *func_02001bbc(Unk020f187c *a);
s32 func_02001bec(Unk020f187c *a, void *b, u32 c, const char *d, s32 e);
void func_02001c34(Unk020f187c *a);
s32 func_02001c50(Unk020f187c *a);
s32 func_02001cc4(Unk020f187c *a);
u32 func_02001d0c(Unk020f187c *a);
s32 func_02001d70(Unk020f187c *a);
s32 func_02001d80(Unk020f187c *a, void *b, u32 c, const char *d);
s32 func_02001dd8(Unk020f187c *a, void *b, u32 c, s32 d, u8 e);
s32 func_02001e8c(Unk020f187c *a, void *b, u32 c, const char *d, s32 e);
s32 func_02001ecc(Unk020f187c *a, void *b, u32 c, const char *d, u8 e);
s32 func_02001f54(Unk020f187c *a, void *b, u32 c);
s32 func_02001f80(Unk020f187c *a);
s32 func_02001f94(Unk020f187c *a, void *b, u32 c, u32 d);
s32 func_02001fb0(Unk020f187c *a, const char *b);
s32 func_02001fd4(Unk020f187c *a, const char *b);
s32 func_02002000(Unk020f187c *a, void *b, u32 c, const char *d);
const char *func_020020a8(u32 a);

extern Unk020f18ac *data_020f18ac;
