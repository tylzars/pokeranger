#include "main/code_02006dbc.h"

#pragma thumb off

void func_02006dbc(u32 *a, Unk02006dbc *b) {
    s32 c;
    s32 d;

    if (b == 0) {
        return;
    }
    c = ((s32) b - ((s32) a + 8)) / 688;
    d = c >> 5;
    a[d] &= ~(1 << (c % 32));
    b->vfunc_00();
}
