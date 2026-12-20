#include "main/code_020649b8.h"
#include "main/code_0200889c.h"
#include "main/code_02064cd0.h"
#include "main/code_0200568c.h"

#pragma thumb off

void func_020649b8() {}

s32 func_020649bc() {
    return 0x1000;
}

void func_020649c4(Unk020649b8 *a) {
    Unk020649b8B *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_3c) {
        if ((p->mUnk_07 & 1) != 0) {
            func_02064e58((UnkStruct_02064f60 *) p);
        }
    }
    for (p = a->mUnk_00; p != 0; p = p->mUnk_3c) {
        func_02064cd0((UnkStruct_02064f60 *) p);
        p->mUnk_07 &= ~2;
    }
}
