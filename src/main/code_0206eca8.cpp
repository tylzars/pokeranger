#include "main/code_0206eca8.h"
#include "main/code_0206b564.h"

#pragma thumb off

int func_0206eca8(Unk0206a318C *a) {
    int b;
    int c;
    Unk0206a318B *p;
    c = 0;
    b = 0;
    p = a->mUnk_00;
    if (p && p->mUnk_00 != 0) {
        b = 1;
    }
    if (b) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (c) {
        if (p->mUnk_28 == 0) {
            return 1;
        }
    } else if (p) {
        if (GetEffectLifeBySerial(p->mUnk_58, a) == 0) {
            return 1;
        }
    }
    return 0;
}
