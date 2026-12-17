#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02053f40.h"
#include "code_020c3de4.h"
#include "code_020c1504.h"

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
void func_020c7ce8(void (*a)(Unk020b4998 *), s32 b);
void DC_FlushAll(void);
void DC_WaitWriteBufferEmpty(void);
}

void func_020b494c(void *a);
void *func_020b4974(void *a);
void func_020b4988(s32 a);
void func_020b4998(Unk020b4998 *a);
void func_020b49e0(UnkStruct_020b4d5c *a, Vec3 *b);
void func_020b4a14(UnkStruct_020b4d5c *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, Unk020b4a14 *h);
