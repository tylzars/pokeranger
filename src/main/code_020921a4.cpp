#include "main/code_020921a4.h"
#include "main/code_02091280.h"
#include "main/code_020043d8.h"
#include "main/code_020043f4.h"
#include "main/code_02006fc0.h"
#include "main/code_01ff8000.h"
#include "main/code_02007010.h"
#include "main/code_02090bfc.h"
#include "main/code_02044bd4.h"
#include "main/code_020701e4.h"
#include "main/code_02002398.h"
#include "main/code_020935ec.h"
#include "main/code_020951d8.h"

#pragma thumb off

void func_0209248c(Unk02007048 *a, s32 b, s32 c) {
    u16 r4;
    a->mUnk_48 = b;
    Vec3 v = *(Vec3 *) &a->mUnk_4c;
    Vec3 w = v;
    r4 = func_02006fc0((Unk02006fc8 *) a);
    func_02006fc8(a, 0x7fff);
    w.x += c;
    func_0200702c(a, &w);
    func_01ff838c(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    w.y += c;
    func_0200702c(a, &w);
    func_01ff838c(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    w.x -= c;
    func_0200702c(a, &w);
    func_01ff838c(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    w.y -= c;
    func_0200702c(a, &w);
    func_01ff838c(a);
    func_02006fc8(a, r4);
    a->mUnk_48 = 0;
    func_0200702c(a, &v);
}

void Unk02092d04::vfunc_71() {
    s32 r6;
    s32 i;
    s32 f;
    func_020937bc(this);
    ((UnkStruct_0200568c *) this)->UnkStruct_0200568c::func_0200426c();
    if ((mUnk_418 & 0x3e0) == 0) {
        return;
    }
    r6 = func_0200446c((UnkStruct_0200568c *) this);
    if (r6 == 0) {
        return;
    }
    if (mUnk_5c0 != 0) {
        func_0209248c(mUnk_5c0, r6, mUnk_408);
    }
    f = 0;
    if (mUnk_494 != 0) {
        if (mUnk_494->mUnk_36 == 1) {
            f = 1;
        }
    }
    if (f == 0) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_5c4[i] != 0) {
            func_0209248c((Unk02007048 *) mUnk_5c4[i], r6, mUnk_408);
        }
    }
}

// non-matching: size: the pool load of the member offset and its add into r0 sit between the field copies at
// +0x78..+0x88 where mine places them at +0xd0; the multiply at +0x9c writes r2 where r1; 8 bytes smaller
void func_020922dc(Unk02092d04 *a) {
    s32 r5;
    s32 r1;
    if (func_020043d8((UnkStruct_020346f0 *) a) != 0) {
        if ((a->mUnk_418 & 0xe000) == 0) {
            Vec3 v = *a->vfunc_76();
            v.y = 0;
            if (a->mUnk_498 != 0) {
                v.x += a->mUnk_498->mUnk_11 << 9;
                v.z -= a->mUnk_498->mUnk_12 << 9;
            }
            a->mUnk_49c.mUnk_04 = v;
            r5 = a->mUnk_520.mUnk_7c;
            r1 = (func_02090bfc() - 1) * 10000;
            r1 = ((r5 - 1) * r1 / 29) / 10000 + 1;
            if (r1 > 30) {
                r1 = 30;
            } else if (r1 < 1) {
                r1 = 1;
            }
            a->mUnk_49c.mUnk_31 = r1;
            func_01ffef2c(&a->mUnk_49c);
            func_020951d8(&a->mUnk_520, 0);
        } else {
            func_020951d8(&a->mUnk_520, 1);
        }
    }
}

// non-matching: size: the pointer member is loaded again in each outer iteration, then add #32 and mla, where
// mine hoists the add into ip before the loops; 4 bytes smaller
Unk02092d04L *func_02092260(Unk02092d04 *a, s32 b) {
    s32 i;
    s32 j;
    if (a->mUnk_490 != 0 && a->mUnk_494 != 0) {
        for (i = 0; i < 4; i++) {
            Unk020f4734C *v1 = &a->mUnk_490->mUnk_20[i];
            for (j = 0; j < 4; j++) {
                if (b == v1->mUnk_04[j].mUnk_00) {
                    return &a->mUnk_494->mUnk_38[i];
                }
            }
        }
    }
    return 0;
}

s32 Unk02092d04::vfunc_26(s32 a, u32 b, s32 c) {
    s32 r = -1;
    s32 i;
    if (mUnk_50c != 1) {
        return -1;
    }
    if (a == 0) {
        return -1;
    }
    Unk020f4734B *p = mUnk_490;
    if (p != 0 && mUnk_494 != 0) {
        for (i = 0; i < 4; i++) {
            Unk020f4734C *row = &p->mUnk_20[i];
            s32 j;
            for (j = 0; j < 4; j++) {
                if (a == row->mUnk_04[j].mUnk_00) {
                    if (b >= row->mUnk_04[j].mUnk_01) {
                        if (row->mUnk_00 != 0 || c == 1) {
                            return 1;
                        }
                    }
                    r = 0;
                }
            }
        }
    }
    return r;
}
