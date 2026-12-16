#include "main/code_0201efe8.h"
#include "cpu_copy_fill.h"

#pragma thumb off

void func_0201f008(void *a, u32 b) {
    vu32 m = 0;
    MIi_CpuClearFast(m, a, b);
}

void func_0201efe8(void *a, u32 b, u32 c) {
    vu32 m = b;
    MIi_CpuClearFast(m, a, c);
}

#pragma thumb on
