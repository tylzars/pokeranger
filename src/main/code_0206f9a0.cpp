#include "main/code_0206f9a0.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

void func_0206f9a0(Unk0206f9a0 *a) {
    a->mUnk_04 = 0;
    a->mUnk_06 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0a = 0;
    a->mUnk_0c = 0;
    MI_CpuFill8(&a->mUnk_10, 0, 0x20);
}
