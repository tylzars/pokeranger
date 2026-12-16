#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02074ad4.h"

// Declared here until the code that defines them is added.
struct Unk02001c50B {
    /* 00 */ u32 mUnk_00[5];
};
extern Unk02001c50B data_020dc698;
extern char data_020e4204[];
extern char data_020e41ec[];
extern char data_020e41f8[];
extern "C" void DC_FlushRange(const void *a, u32 b);
extern "C" void func_020b2e8c(void *a, void *b, void *c, u32 d);
s32 func_020b33e8(void *a, void *b);
s32 func_020b3354(void *a);
s32 func_020b2ed4(void *a);
void func_020b446c(void *a);
s32 func_020b4224(void *a, const char *b, void *c, u32 d, s32 e, s32 f, s32 g);
void func_020b4448(void *a, const char *b);
s32 func_020b4434(void *a);
s32 func_020b43c8(void *a);
s32 func_020b4334(void *a, void *b, s32 c);
s32 func_020b42e8(void *a, void *b);
s32 func_020b42b4(void *a, void *b);
u32 func_020b43f4(void *a);
s32 func_020b4284(void *a);
s32 func_020b4384(void *a, void *b);
void func_020b34a8(void *a);
void func_020b34c8(void *a);

s32 func_02001afc(Unk02001af4 *a);
u32 func_02001b18(Unk02001af4 *a);
s32 func_02001b1c(Unk02001af4 *a);
s32 func_02001b34(Unk02001af4 *a);
s32 func_02001b50(Unk02001af4 *a);
s32 func_02001b68(Unk02001af4 *a);
s32 func_02001b84(Unk02001af4 *a);
u32 func_02001ba4(Unk02001af4 *a);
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
