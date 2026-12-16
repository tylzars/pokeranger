#include "main/code_02096524.h"
#include "cpu_copy_fill.h"

#pragma thumb on

void func_02096524(Unk02096248 *a) {
    vu32 m = a->mUnk_13 * 0x11111111;
    MIi_CpuClearFast(m, a->mUnk_04, a->mUnk_08);
    a->mUnk_0b = a->mUnk_0d;
    a->mUnk_0c = a->mUnk_0e;
}
