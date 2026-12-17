#include "main/code_0206ee78.h"
#include "main/code_0206e808.h"

#pragma thumb off

void func_0206ee78(Unk020655e0C *a, Vec3 *b) {
    int c;
    int d;
    Unk020655e0B *p;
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
    if (p) {
        if (func_0206e808(p->mUnk_00)) {
            p->mUnk_10.x = b->x;
            p->mUnk_10.y = b->y;
            p->mUnk_10.z = b->z;
        }
    }
}
