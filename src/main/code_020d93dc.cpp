#include "main/code_020d93dc.h"

#pragma thumb off
#pragma optimize_for_size off

extern "C" void __end__catch(Unk020d93dc *p) {
    void *a;
    void (*b)(void *, s32);

    a = p->mUnk_00;
    if (a != 0) {
        b = p->mUnk_08;
        if (b != 0) {
            b(a, -1);
        }
    }
}
