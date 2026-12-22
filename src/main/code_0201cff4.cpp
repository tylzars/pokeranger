#include "main/code_0201cff4.h"
#include "main/code_020b51f8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0201cf54.h"

#pragma thumb on

void func_0201d0d4(u32 *a) {
    *a = 0;
}

Unk0201cf54::Unk0201cf54() {
    s32 i;
    Unk020b5214B *p;
    mUnk_000.mUnk_00 = 0;
    mUnk_000.mUnk_04 = 0;
    mUnk_000.mUnk_08 = 0;
    mUnk_000.mUnk_0c = 0;
    mUnk_010.mUnk_00 = 0;
    mUnk_010.mUnk_04 = 0;
    mUnk_010.mUnk_08 = 0;
    mUnk_010.mUnk_0c = 0;
    mUnk_020.mUnk_00 = 0;
    mUnk_020.mUnk_04 = 0;
    mUnk_020.mUnk_08 = 0;
    mUnk_020.mUnk_0c = 0;
    __cxa_vec_ctor((u8 *) mUnk_2b0, 32, 4, (void (*)(void *)) func_0201d0d4, (void (*)(void *)) func_0201d028);
    data_020f18c0 = this;
    if (mUnk_020.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &mUnk_020);
    }
    mUnk_020.mUnk_00 = 0;
    mUnk_020.mUnk_04 = 32;
    p = (Unk020b5214B *) ((u8 *) this + 0x30);
    for (i = 0; i < 32; i++) {
        func_020b5354(&mUnk_020, p, 1, 1);
        p++;
    }
}

Unk0201cf54::~Unk0201cf54() {
    data_020f18c0 = 0;
    __cxa_vec_cleanup((u8 *) mUnk_2b0, 32, 4, (void (*)(void *)) func_0201d028);
}

void func_0201d028() {}

void func_0201cff4(Unk0201cf54 *a) {
    if (a->mUnk_000.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) a);
    }
    a->mUnk_000.mUnk_00 = 0;
    a->mUnk_000.mUnk_04 = 0x200;
    if (a->mUnk_010.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_010);
    }
    a->mUnk_010.mUnk_00 = 0;
    a->mUnk_010.mUnk_04 = 0x200;
}
