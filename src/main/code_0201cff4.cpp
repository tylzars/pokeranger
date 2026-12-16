#include "main/code_0201cff4.h"
#include "main/code_020b51f8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/unk_types.h"

#pragma thumb on

void func_0201d0d4(u32 *a) {
    *a = 0;
}

Unk0201cf54 *func_0201d054(Unk0201cf54 *a) {
    s32 i;
    Unk020b5214B *p;
    a->mUnk_000.mUnk_00 = 0;
    a->mUnk_000.mUnk_04 = 0;
    a->mUnk_000.mUnk_08 = 0;
    a->mUnk_000.mUnk_0c = 0;
    a->mUnk_010.mUnk_00 = 0;
    a->mUnk_010.mUnk_04 = 0;
    a->mUnk_010.mUnk_08 = 0;
    a->mUnk_010.mUnk_0c = 0;
    a->mUnk_020.mUnk_00 = 0;
    a->mUnk_020.mUnk_04 = 0;
    a->mUnk_020.mUnk_08 = 0;
    a->mUnk_020.mUnk_0c = 0;
    func_020dab14((u8 *) a->mUnk_2b0, 32, 4, (void (*)(void *)) func_0201d0d4, (void (*)(void *)) func_0201d028);
    data_020f18c0 = (Unk020f18c0 *) a;
    if (a->mUnk_020.mUnk_08 != 0) {
        func_020b51f8((Unk020b51f8 *) &a->mUnk_020);
    }
    a->mUnk_020.mUnk_00 = 0;
    a->mUnk_020.mUnk_04 = 32;
    p = (Unk020b5214B *) ((u8 *) a + 0x30);
    for (i = 0; i < 32; i++) {
        func_020b5354(&a->mUnk_020, p, 1, 1);
        p++;
    }
    return a;
}

Unk0201cf54 *func_0201d02c(Unk0201cf54 *a) {
    data_020f18c0 = 0;
    func_020daa10((u8 *) a->mUnk_2b0, 32, 4, (void (*)(void *)) func_0201d028);
    return a;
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
