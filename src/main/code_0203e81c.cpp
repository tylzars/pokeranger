#include "main/code_0203e81c.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_02043d44.h"
#include "main/code_0203fd6c.h"
#include "main/code_0204487c.h"

#pragma thumb on

int UnkStruct_020346f0::func_0203e81c() {
    UnkStruct_020346f0 *b = 0;
    s32 c = 0x7fffffff;
    for (UnkStruct_020346f0 *d = mUnk_48c->mUnk_00; d != 0; d = d->mUnk_490) {
        if (d != this && (d->mUnk_418 & 0x10) && d->mUnk_4a0 == 2 && d->mUnk_632 == 0 && d->mUnk_633 == 0) {
            if (vfunc_4() != d->vfunc_4()) {
                Vec3 *e = vfunc_76();
                Vec3 *f = d->vfunc_76();
                s32 g = e->x - f->x;
                e = vfunc_76();
                f = d->vfunc_76();
                s32 h = e->z - f->z;
                s32 i = func_020446f0(g, h);
                if (i < func_02043d44() && i < c) {
                    if (func_020413f0(func_0204487c(func_020c1b28(g, h))) != 0) {
                        b = d;
                        c = i;
                    }
                }
            }
        }
    }
    if (b != 0) {
        func_02007830((Unk02003260G *) &mUnk_608, (Unk02003260A *) b);
        return 55;
    }
    return 0;
}

void UnkStruct_020346f0::func_0203e924() {
    mUnk_418 &= ~0x10;
    func_0203fd6c(0x73);
    mUnk_418 |= 4;
}
