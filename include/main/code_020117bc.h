#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_02003260.h"
#include "main/code_020054e0.h"
#include "main/code_020140ac.h"
#include "main/code_020346f0.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_02058000.h"
#include "main/code_0200cd7c.h"
#include "code_020c1734.h"
#include "fixed_vector_math_4.h"
#include "code_020c1b28.h"

struct Unk020117bcA {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u8 pad_04[0x2];
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 pad_08[0x4];
};

s32 func_020117bc(UnkStruct_02007bc4 *a);
s32 func_020117f4(UnkStruct_02007bc4 *a);
s32 func_02011824(UnkStruct_02007bc4 *a, Vec3 *b);
s32 func_0201194c(UnkStruct_02007bc4 *a);
s32 func_02011c64(UnkStruct_02007bc4 *a);
s32 func_02011f04(UnkStruct_02007bc4 *a, Vec3 *b);
s32 func_02011fb8(UnkStruct_02007bc4 *a);
s32 func_020120f8(UnkStruct_02007bc4 *a, s32 b, s32 c, s32 d);
s32 func_02012310(UnkStruct_02007bc4 *a);

// Declared here until the code that defines them is added.
s32 func_0201233c(UnkStruct_02007bc4 *a);
s32 func_02058510(void *a, Vec3 *b, s32 c);
