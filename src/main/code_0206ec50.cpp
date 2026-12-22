#include "main/code_0206ec50.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void func_0206ec50(Unk0206a318C *a, Vec3 *b) {
    Unk0206a318B *p;
    int c;
    int d;
    c = 0;
    d = 0;
    p = a->mUnk_00;
    if (p && p->mUnk_00 != 0) {
        d = 1;
    }
    if (d) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (!c) {
        p = 0;
    }
    func_0206e48c(p, b);
}
