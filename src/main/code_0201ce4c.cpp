#include "main/code_0201ce4c.h"
#include "main/code_0201ce48.h"
#include "main/code_0201cf30.h"
#include "main/code_0201cf48.h"
#include "main/code_020b51f8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0201c9c4.h"

#pragma thumb on

Unk0201c9c4::Unk0201c9c4() {
    s32 i;
    Unk020b5214B *p;
    __cxa_vec_ctor((u8 *) mUnk_030, 8, 16, (void (*)(void *)) func_0201cf30, (void (*)(void *)) func_0201ce48);
    mUnk_ab0.mUnk_00 = 0;
    mUnk_ab0.mUnk_04 = 0;
    mUnk_ab0.mUnk_08 = 0;
    mUnk_ab0.mUnk_0c = 0;
    __cxa_vec_ctor((u8 *) mUnk_ac0, 128, 8, (void (*)(void *)) func_0201cf48, (void (*)(void *)) func_0201ce4c);
    data_020f18bc = this;
    if (mUnk_ab0.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &mUnk_ab0);
    }
    mUnk_ab0.mUnk_00 = 0;
    mUnk_ab0.mUnk_04 = 128;
    p = (Unk020b5214B *) ((u8 *) this + 0xb0);
    for (i = 0; i < 128; i++) {
        func_020b5354(&mUnk_ab0, p, 1, 1);
        p++;
    }
}

Unk0201c9c4::~Unk0201c9c4() {
    data_020f18bc = 0;
    __cxa_vec_cleanup((u8 *) mUnk_ac0, 128, 8, (void (*)(void *)) func_0201ce4c);
    __cxa_vec_cleanup((u8 *) mUnk_030, 8, 16, (void (*)(void *)) func_0201ce48);
}

void func_0201ce4c() {}
