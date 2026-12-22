#include "main/code_02097e70.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

MessageBitmap *data_020f4748;

MessageBitmap::MessageBitmap() {
    data_020f4748 = this;
    mUnk_04 = 2;
}

#pragma thumb off

#pragma thumb on

MessageBitmap::~MessageBitmap() {
    if ((mUnk_04 & 1) != 0) {
        func_020b20b0(mUnk_0c);
    }
}
#pragma thumb off

#pragma thumb on

static inline void *func_02097ea4_inline(s32 n, s32 m) {
    return func_020b20e8(n * m);
}

void func_02097ed8(MessageBitmap *a, s32 b) {
    if (b != 0) {
        a->mUnk_04 |= 2;
    } else {
        a->mUnk_04 &= ~2;
    }
}

void func_02097ea4(MessageBitmap *a, s32 b, s32 c, u8 *d) {
    a->mUnk_04 = 2;
    a->mUnk_08 = b;
    a->mUnk_09 = c;
    if (d == 0) {
        a->mUnk_0c = (u8 *) new Unk02097e70[a->func_v1()];
        a->mUnk_04 |= 1;
    } else {
        a->mUnk_0c = d;
    }
}

void MessageBitmap::func_v0() {
    u8 c = mUnk_11;
    s32 n = func_v1();
    MI_CpuFill8(mUnk_0c, (u8) (c | (c << 4)), n);
    mUnk_13 = 0;
    mUnk_14 = 0;
}

s32 MessageBitmap::func_v1() {
    return mUnk_08 * mUnk_09 * 32;
}

#pragma thumb off
