#pragma once

#include "types.h"

class UnkStruct_020b4d5c;

struct Unk020b4998 {
    /* 00 */ u8 pad_00[0x80];
    /* 80 */ s32 mUnk_80;
};

struct Unk020b4a14 {
    /* 00 */ s32 mUnk_00[16];
};

extern s32 data_020f4ffc;
extern void (*data_020f4ff8)(Unk020b4998 *a);
extern Vec3 data_020df538;
extern Vec3 data_020df544;

extern "C" {

void DC_FlushAll(void);
void IC_InvalidateAll(void);
void DC_WaitWriteBufferEmpty(void);
}

void func_020b494c(void *a);
void *func_020b4974(void *a);
void func_020b4988(s32 a);
void func_020b4998(Unk020b4998 *a);
void func_020b49e0(UnkStruct_020b4d5c *a, Vec3 *b);
void func_020b4a14(UnkStruct_020b4d5c *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, Unk020b4a14 *h);

extern s32 data_020f5000;
