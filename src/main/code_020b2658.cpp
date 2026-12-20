#include "main/code_020b2658.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

void func_020b2658(void *a, u32 b) {
    if (b == 0) {
        return;
    }
    UnkStruct_020b2690 *c = func_020b26b0(a, b, 0, &data_020f1864->mUnk_04);
    c->vfunc_38(b);
}
