#include "main/code_0203f704.h"
#include "main/code_02040018.h"
#include "main/code_0204124c.h"
#include "main/code_02043d44.h"
#include "main/code_020446f0.h"

#pragma thumb on

u16 UnkStruct_020346f0::func_0203f704() {
    UnkStruct_020346f0 *v1[10];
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
        if (mUnk_4a0 == 0) {
            v2 = func_0204124c();
        }
        n = 0;
        p = mUnk_2f8->mUnk_19a0;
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
                d = func_020446f0(r->x - mUnk_5f8.x, s->z - mUnk_5f8.z);
                if (d > func_02043d84() && d < v2) {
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
                const Vec3 &w = p->vfunc_42();
                mUnk_688 = w.x;
                mUnk_68c = w.y;
                mUnk_690 = w.z;
            } else {
                r = p->vfunc_76();
                mUnk_688 = r->x;
                mUnk_68c = r->y;
                mUnk_690 = r->z;
            }
            mUnk_653 = 1;
            return 3;
        }
    }
    return 36;
}
