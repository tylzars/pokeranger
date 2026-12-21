#pragma once

#include "types.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"

class MessageBitmap;

struct Unk02097e70 {
    static void *operator new[](unsigned long a) {
        return func_020b20e8(a);
    }
    /* 00 */ u8 mUnk_00;
};

void func_02097ea4(MessageBitmap *a, s32 b, s32 c, u8 *d);
void func_02097ed8(MessageBitmap *a, s32 b);
