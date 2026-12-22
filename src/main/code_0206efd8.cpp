#include "main/code_0206efd8.h"
#include "main/code_0206b94c.h"

#pragma thumb off

BOOL func_0206efd8(Unk0206a318C *a) {
    int c = 0;
    int b = 0;
    Unk0206a318B *p = a->mUnk_00;
    if (p && p->mUnk_00 != 0) {
        b = 1;
    }
    if (b) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (!c) {
        if (p == 0) {
            return 0;
        }
        return IsEffectAliveBySerial(p->mUnk_58, a);
    }
    return 1;
}
