#include "main/code_02045a9c.h"

#pragma thumb off

// non-matching: size: 4 bytes larger; the byte at [r0, #14] is loaded into r0 and compared, then a separate mov r0, #0
// / bx lr follows, not mov r0, #0 before the compare with bxeq lr
int func_02045a9c(UnkStruct_02045bc0 *a, s32 b, s32 c) {
    u8 *p = (u8 *) a + b * 0x8c;
    u8 *q = p + c;
    u8 t = q[0xe];
    s32 r = 0;
    if (t != 0) {
        if (c <= *(s32 *) (p + 0x18)) {
            r = 1;
        }
    }
    return r;
}

u8 func_02045ac8(UnkStruct_02045bc0 *a, s32 b) {
    return *((u8 *) a + b * 0x8c + 0xd);
}

s32 func_02045ad8(UnkStruct_02045bc0 *a, s32 b) {
    return *(s32 *) ((u8 *) a + b * 0x8c + 0x18);
}

void func_02045ae8(UnkStruct_02045bc0 *a, s32 b, s32 c) {
    *(s32 *) ((u8 *) a + b * 0x8c + 0x18) = c;
}

void func_02045af8(UnkStruct_02045bc0 *a, s32 b, u8 c) {
    *((u8 *) a + b * 0x8c + 0xd) = c;
}

u8 func_02045b08(UnkStruct_02045bc0 *a, s32 b) {
    return *((u8 *) a + b * 0x8c + 0xc);
}

void func_02045b18(UnkStruct_02045bc0 *a, s32 b, u8 c) {
    *((u8 *) a + b * 0x8c + 0xc) = c;
    a->vfunc_11(b, c == 0);
}

void func_02045b4c(UnkStruct_02045bc0 *a) {
    if (func_02045ac8(a, 0) != 0) {
        a->vfunc_9(0);
    }
}

void func_02045b7c(UnkStruct_02045bc0 *a) {
    UnkStruct_02046e18 *p;
    for (p = a->mUnk_04; p != 0; p = p->mUnk_04) {
        p->func_v5();
    }
    a->func_02045bc0(0);
}
