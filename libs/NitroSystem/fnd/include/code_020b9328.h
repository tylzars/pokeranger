#pragma once

#include "types.h"
#include "code_020ba6f4.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Unk020b9328B {
    /* 0x00 */ Unk020ba6f4 mUnk_00;
    /* 0x14 */ Unk020ba6f4 mUnk_14;
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ s32 mUnk_30;
} Unk020b9328B;

typedef struct Unk020b9328 {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ Unk020ba6f4 mUnk_0c;
    /* 0x20 */ Unk020ba6f4 mUnk_20;
    /* 0x34 */ Unk020ba6f4 mUnk_34;
    /* 0x48 */ u32 mUnk_48;
    /* 0x4c */ s32 mUnk_4c;
} Unk020b9328;

extern u8 data_020df550[];
extern u8 data_020df55c[];
extern u8 data_020df568[];
extern u8 *data_020f11a0[];

s32 func_020b9328(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020b9328B *d, Unk020ba6f4B *e);
s32 func_020b95a4(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020b9328B *d, Unk020ba6f4B *e);
s32 func_020b9650(Unk020b9328B *a, Unk020ba6f4 *b);
void func_020b9694(Unk020b9328B *a);
void func_020b96c8(Unk020b9328B *a);
void func_020b96f0(Unk020b9328 *a);
void func_020b9730(Unk020b9328 *a);
Unk020b9328 *func_020b976c(void);
s32 func_020b97a0(Unk020b9328 *a, Unk020ba6f4 *b, Unk020ba6f4B *c);
s32 func_020b995c(u8 *a, Unk020ba6f4 *b, s32 c);
s32 func_020b9b34(Unk020ba6f4 *a, u8 **b, s32 c, Unk020ba6f4B *d);
u32 func_020b9ca8(u32 a);
void func_020b9d3c(u32 *a, u32 *b, u32 *c, s32 d, u32 e);
void func_020b9e7c(u32 *a, u32 *b, s32 c, u32 *d);
s32 func_020b9f68(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4B *c);
void func_020ba0c4(void *a, void *b, void *c, Unk020ba6f4 *d, void *e);
void func_020ba120(Unk020ba6f4 *a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4B *d);

void func_020b7f60(void *a);
void *func_020b7fa8(s32 a);
void func_020b85d4(void *a, void *b, void *c, Unk020ba6f4 *d, void *e, s32 f);
void func_020b8dd8(void *a, void *b, void *c, Unk020ba6f4 *d, void *e);
u32 func_020b916c(u32 a, u32 b, u32 c);
s32 func_020b92ac(Unk020ba6f4 *a, Unk020b9328B *b, s32 c, Unk020ba6f4B *d);
void func_020ba154(s32 a, Unk020ba6f4 *b, Unk020ba6f4 *c, Unk020ba6f4 *d, Unk020ba6f4B *e);
void func_020badb8(Unk020ba6f4 *a, s32 b);
s32 func_020baf18(Unk020ba6f4 *a, s32 b);
s32 func_020bb040(Unk020ba6f4 *a, Unk020ba6f4 *b, s32 c);
s32 func_020bb15c(Unk020ba6f4 *a, Unk020ba6f4 *b, s32 c);
void func_020bb260(u32 *a, u32 *b, u32 *c, s32 d);
u32 func_020bb374(u32 *a, u32 *b, u32 *c, s32 d);
void func_020bb4c4(u32 *a, u32 *b, s32 c);
void func_020bbf38(Unk020ba6f4 *a);
void func_020bbf98(Unk020ba6f4 *a, s32 b);
void func_020bc018(Unk020ba6f4 *a);
s32 func_020bc094(Unk020ba6f4 *a);
s32 func_020bba08(Unk020ba6f4 *a, s32 b);

#ifdef __cplusplus
}
#endif
