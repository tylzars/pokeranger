#include "main/code_0206eefc.h"
#include "main/code_0206e838.h"

#pragma thumb off

void func_0206eefc(Unk0206a318C *a, Vec3 *b) {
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
    if (p) {
        if (func_0206e848(p->mUnk_00)) {
            p->mUnk_04.x = b->x;
            p->mUnk_04.y = b->y;
            p->mUnk_04.z = b->z;
        } else if (!func_0206e838(p->mUnk_00)) {
            p->mUnk_04.x = b->x;
            p->mUnk_04.y = b->y;
            p->mUnk_04.z = b->z;
        }
    }
}
