#include "main/code_0202ac88.h"

#pragma thumb off

u32 *func_0202ac94(u32 a) {
    u32 *p = data_020f1988;
    if (data_020f1980 + a > 0x800) {
        data_020f1980 = 0;
    }
    u32 i = data_020f1980;
    u32 n = i + a;
    u32 *r = p + i;
    data_020f1980 = n;
    return r;
}

void func_0202ac88(u32 *a) {
    *a = 0;
}
