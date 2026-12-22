#pragma once

#include "types.h"

struct Unk02097f4c;
class UnkStruct_02097f74;

struct Unk020982c0B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04[1];
};

struct Unk020982c0C {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04[400];
};

extern u8 data_020ed600[];
extern char data_020ed604[];

u32 func_020982c0(Unk02097f4c *a, u32 b, u16 *c);
u16 *func_02098350(UnkStruct_02097f74 *a, Unk020982c0B *b, s32 c);
u32 func_0209836c(Unk02097f4c *a, u32 b, u16 *c);
u16 *func_02098448(Unk02097f4c *a, u16 *b, u16 *c);
