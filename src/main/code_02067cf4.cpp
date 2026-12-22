#include "main/code_02067cf4.h"
#include "main/code_02066e28.h"

#pragma thumb off

void func_02067cf4(Unk02067cf4 *p, PolygonEffect *q) {
    p->mUnk_00 = q;
    if (q != 0) {
        p->mUnk_04 = q->mUnk_30;
    } else {
        p->mUnk_04 = 0;
    }
}
