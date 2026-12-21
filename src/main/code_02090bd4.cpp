#include "main/code_02090bd4.h"
#include "main/code_02090bfc.h"

#pragma thumb off

void func_02090bd4(Unk02090bd4 *a, s32 b) {
    u32 c;
    c = func_02090bfc(a);
    a->mUnk_31 = (u32) (c * b) >> 5;
}
