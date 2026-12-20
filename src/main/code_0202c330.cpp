#include "main/code_0202c330.h"
#include "main/code_0202ad04.h"

#pragma thumb off

Unk0202c330 **func_0202c35c(Unk0202c330 *a) {
    return (Unk0202c330 **) ((u8 *) data_020f3988 + 4);
}

void func_0202c330(Unk0202c330 *a, Unk0202c330 **b) {
    if (*b != 0) {
        (*b)->mUnk_24 = a;
        a->mUnk_20 = *b;
    } else {
        a->mUnk_20 = 0;
    }
    a->mUnk_24 = 0;
    *b = a;
}
