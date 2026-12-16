#include "main/code_0201ce4c.h"
#include "main/code_0201ce48.h"
#include "main/code_0201cf30.h"
#include "main/code_0201cf48.h"
#include "main/code_020b51f8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/unk_types.h"

#pragma thumb on

Unk0201c9c4 *func_0201ce8c(Unk0201c9c4 *a) {
    s32 i;
    Unk020b5214B *p;
    func_020dab14((u8 *) a->mUnk_030, 8, 16, (void (*)(void *)) func_0201cf30, (void (*)(void *)) func_0201ce48);
    a->mUnk_ab0.mUnk_00 = 0;
    a->mUnk_ab0.mUnk_04 = 0;
    a->mUnk_ab0.mUnk_08 = 0;
    a->mUnk_ab0.mUnk_0c = 0;
    func_020dab14((u8 *) a->mUnk_ac0, 128, 8, (void (*)(void *)) func_0201cf48, (void (*)(void *)) func_0201ce4c);
    data_020f18bc = (Unk020f18bc *) a;
    if (a->mUnk_ab0.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_ab0);
    }
    a->mUnk_ab0.mUnk_00 = 0;
    a->mUnk_ab0.mUnk_04 = 128;
    p = (Unk020b5214B *) ((u8 *) a + 0xb0);
    for (i = 0; i < 128; i++) {
        func_020b5354(&a->mUnk_ab0, p, 1, 1);
        p++;
    }
    return a;
}

Unk0201c9c4 *func_0201ce50(Unk0201c9c4 *a) {
    data_020f18bc = 0;
    func_020daa10((u8 *) a->mUnk_ac0, 128, 8, (void (*)(void *)) func_0201ce4c);
    func_020daa10((u8 *) a->mUnk_030, 8, 16, (void (*)(void *)) func_0201ce48);
    return a;
}

void func_0201ce4c() {}
