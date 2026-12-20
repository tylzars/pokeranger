#include "main/code_0202c190.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_0202c330.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201cff4.h"
#include "main/code_0201c968.h"
#include "main/code_02003260.h"

#pragma thumb off

Unk0202c330 *func_0202c190(Unk0202c330 *a) {
    *(const void **) a = data_020e64c4;
    if ((a->mUnk_14 & 0x200) == 0 && a->mUnk_10 != 0) {
        func_020b20b0(a->mUnk_10);
    }
    if (a->mUnk_0c != 0) {
        func_0201cf54((Unk0201cf54 *) data_020f18c0, a->mUnk_0c);
    }
    if (a->mUnk_08 != 0) {
        func_0201c970((Unk0201c9c4 *) data_020f18bc, a->mUnk_08);
    }
    if (a->mUnk_20 != 0) {
        a->mUnk_20->mUnk_24 = a->mUnk_24;
    }
    if (a->mUnk_24 != 0) {
        a->mUnk_24->mUnk_20 = a->mUnk_20;
    } else {
        *func_0202c35c(a) = a->mUnk_20;
    }
    func_020b20cc(a);
    return a;
}
