#include "main/code_0204fc00.h"
#include "main/code_02040018.h"

#pragma thumb off

Unk0204fc00B *func_0204fc00(Unk02040018E *a, int b) {
    if (b > 0) {
        Unk0204fc00B *h = a->mUnk_1ae4;
        Unk0204fc00B *p = h;
        b--;
        while (b != 0 && p != 0) {
            p = p->mUnk_04;
            b--;
        }
        a->mUnk_1ae4 = p->mUnk_04;
        if (a->mUnk_1ae4 != 0) {
            a->mUnk_1ae4->mUnk_00 = 0;
        }
        p->mUnk_04 = 0;
        return h;
    }
    return 0;
}
