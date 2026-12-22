#include "main/code_02064648.h"
#include "main/code_0206450c.h"
#include "main/code_020b20b0.h"
#include "main/code_02064494.h"

#pragma thumb on

u8 *func_02064688(Unk02064694 *a, u32 b) {
    return func_020b4f84(&a->mUnk_08, b);
}

UnkStruct_02064648::UnkStruct_02064648() {
    mUnk_00 = 0;
    mUnk_04 = 0;
    data_020f4580 = (s32) this;
}

UnkStruct_02064648::~UnkStruct_02064648() {
    Unk0206450c *p = mUnk_00;
    while (p != 0) {
        Unk0206450c *q = p->mUnk_04;
        if (p != 0) {
            func_020646a0((Unk020646a0 *) p);
            ::operator delete(p);
        }
        p = q;
    }
    data_020f4580 = 0;
}

#pragma thumb off
