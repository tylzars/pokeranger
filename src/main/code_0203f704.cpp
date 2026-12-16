#include "main/code_0203f704.h"
#include "main/code_02040018.h"
#include "main/code_0204124c.h"
#include "main/code_02043d44.h"
#include "main/code_020446f0.h"

#pragma thumb on

// non-matching: frame, regs, order: the three loads from [sp, #48], [sp, #52], [sp, #56] sit in r3, r2, r1 ahead of the
// stores at +0xc0..+0xd0; each load is followed by its own store
u16 func_0203f704(UnkStruct_020346f0 *a) {
    UnkStruct_020346f0 *v1[10];
    Vec3 v;
    s32 n;
    s32 v2;
    s32 d;
    u32 k;
    UnkStruct_020346f0 *q;
    UnkStruct_020346f0 *p;
    Vec3 *r;
    Vec3 *s;

    if (func_02044ab4(100) < 50) {
        v2 = 9999;
        if (a->mUnk_4a0 == 0) {
            v2 = func_0204124c(a);
        }
        n = 0;
        p = a->mUnk_2f8->mUnk_19a0;
        for (; p != 0; p = p->mUnk_488) {
            q = p->mUnk_494;
            if (q != 0) {
                k = q->mUnk_15;
            } else {
                k = 0;
            }
            if (k == 2) {
                r = p->vfunc_76();
                s = p->vfunc_76();
                d = func_020446f0(r->x - a->mUnk_5f8.x, s->z - a->mUnk_5f8.z);
                if (d > func_02043d84(a) && d < v2) {
                    v1[n++] = p;
                    if (n >= 10) {
                        break;
                    }
                }
            }
        }
        if (n > 0) {
            p = v1[func_02044ab4(n)];
            if (p->vfunc_41()) {
                v = p->vfunc_42();
                a->mUnk_688 = v.x;
                a->mUnk_68c = v.y;
                a->mUnk_690 = v.z;
            } else {
                r = p->vfunc_76();
                a->mUnk_688 = r->x;
                a->mUnk_68c = r->y;
                a->mUnk_690 = r->z;
            }
            a->mUnk_653 = 1;
            return 3;
        }
    }
    return 36;
}
