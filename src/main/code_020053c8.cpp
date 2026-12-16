#include "main/code_020053c8.h"
#include "main/code_020070c8.h"

#pragma thumb on

int func_020053c8(UnkStruct_020053c8 *a, int b) {
    Unk02007048B **p = a->vfunc_50();
    if (p != 0 && p[b] != 0) {
        func_020070c8((Unk02007048 *) a->mUnk_08, p[b]);
        a->mUnk_3f8 = b;
        return 1;
    }
    return 0;
}
