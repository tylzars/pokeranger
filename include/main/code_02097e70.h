#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020b20e8.h"

struct Unk02097e70 {
    static void *operator new[](unsigned long a) {
        return func_020b20e8(a);
    }
    /* 00 */ u8 mUnk_00;
};

void func_02097ea4(UnkStruct_02097ef0 *a, u8 b, u8 c, u8 *d);
void func_02097ed8(UnkStruct_02097ef0 *a, s32 b);
