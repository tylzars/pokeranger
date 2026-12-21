#include "main/code_020073a0.h"
#include "main/code_02007354.h"
#include "main/code_020071b0.h"

#pragma thumb off

void func_020073a0(Unk02007354 *a) {
    Unk02007354 *p;
    Unk02007354 *q;
    Unk02007354 *h;
    s32 v;

    func_02007354(a);
    p = 0;
    q = data_020f1894;
    while (q != 0) {
        if (a->mUnk_28 < q->mUnk_28) {
            break;
        }
        p = q;
        q = q->mUnk_04;
    }
    v = a->vfunc_08()->x;
    h = data_020f1894;
    if (h == 0) {
        data_020f188c = v;
        data_020f1890 = v;
    } else {
        if (data_020f1890 > v) {
            data_020f1890 = v;
        }
        if (data_020f188c < v) {
            data_020f188c = v;
        }
    }
    if (p == 0) {
        a->mUnk_04 = h;
        a->mUnk_08 = 0;
        data_020f1894 = a;
    } else {
        a->mUnk_04 = p->mUnk_04;
        a->mUnk_08 = p;
        p->mUnk_04 = a;
        if (a->mUnk_04 != 0) {
            a->mUnk_04->mUnk_08 = a;
        }
    }
}
