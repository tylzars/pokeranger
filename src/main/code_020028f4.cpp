#include "main/code_020028f4.h"

#pragma thumb on

inline UnkStruct_02013910::UnkStruct_02013910(s32 a) : UnkStruct_020b7ac8(a) {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

// non-matching: order: the call at +0x32 is preceded by ldr r1, [r4, #28]; r1 holds no loaded value before that call; 2
// bytes larger
UnkStruct_020028f4::UnkStruct_020028f4(Unk020067acB *a, s32 b) : UnkStruct_020067ac(a, b) {}
