#include "main/code_0202c6c8.h"
#include "main/code_02045564.h"
#include "main/code_02003260.h"
#include "main/code_02008c90.h"
#include "fixed_vector_math_4.h"
#include "registers.h"
#include "main/code_02044bd4.h"
#include "main/code_020147d4.h"
#include "main/code_02002398.h"
#include "main/code_02001afc.h"
#include "itcm/code_01ffa148.h"
#include "main/code_0202df28.h"
#include "main/code_020452a0.h"
#include "main/code_02045384.h"

#pragma thumb off

void func_0202ca28(UnkStruct_020346f0 *a) {
    Vec3 *v;
    if ((a->mUnk_2bf & 1) == 0) {
        ((UnkStruct_0200568c *) a)->UnkStruct_0200568c::func_0200465c();
        a->mUnk_627 = 0;
        return;
    }
    if (a->mUnk_623 != 0 || a->mUnk_624 != 0) {
        a->mUnk_308 = 0x20000002;
    } else {
        a->mUnk_308 = 0x20000096;
    }
    v = a->vfunc_76();
    a->mUnk_390 = v->x;
    a->mUnk_394 = v->y;
    a->mUnk_398 = v->z;
    Vec3 t = *a->vfunc_76();
    Vec3 u;
    VEC_Add(&t, &a->mUnk_3b4, &u);
    VEC_Add(&u, &a->mUnk_370, &u);
    a->mUnk_370.x = a->mUnk_370.y = a->mUnk_370.z = 0;
    a->mUnk_627 = func_01ffbab0(&a->mUnk_2fc, &t, &u, &u);
    a->vfunc_74(&u);
}

void func_0202c984(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        p->vfunc_43();
        if (p->mUnk_498 != 0) {
            func_020452a0(p->mUnk_498);
        }
    }
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        func_0202dfa0(p);
    }
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        p->vfunc_66();
    }
    func_0202c6c8(a);
    func_0202c724(a);
    a->mUnk_08++;
}

void func_0202c938(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    s32 b = 0;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        p->vfunc_69();
        if (p->mUnk_498 != 0) {
            func_02045590((Unk02044b58 *) p->mUnk_498, b);
        }
    }
}

void func_0202c90c(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        p->vfunc_67();
    }
}

void func_0202c8e0(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        p->vfunc_68();
    }
}

void func_0202c880(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    reg_G3_LIGHT_VECTOR = 0x200;
    reg_G3_LIGHT_COLOR = 0x7fff;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        p->vfunc_70();
        if (p->mUnk_498 != 0) {
            func_02045384(p->mUnk_498);
        }
    }
}

void func_0202c838(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        if (p->mUnk_418 & 0x100000) {
            p->vfunc_70();
            if (p->mUnk_498 != 0) {
                func_02045384(p->mUnk_498);
            }
        }
    }
}

void func_0202c7f0(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    reg_G3_LIGHT_VECTOR = 0x200;
    reg_G3_LIGHT_COLOR = 0x7fff;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        func_01ffb280(p);
    }
}

void func_0202c7cc(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        func_01ffb1d4(p);
    }
}

BOOL func_0202c794(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        if (p->mUnk_4a0 != 3 && (p->mUnk_418 & 0x10)) {
            return 0;
        }
    }
    return 1;
}

void func_0202c724(Unk020346f0C *a) {
    s32 b = 0;
    UnkStruct_020346f0 *p;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        if ((p->mUnk_418 & 0x10) && p->mUnk_4a0 == 2 && p->mUnk_637 != 0) {
            b = 1;
        }
    }
    if (b != 0) {
        a->mUnk_10 = 30;
    }
    if (a->mUnk_10 > 0) {
        a->mUnk_10--;
        a->mUnk_0c = 1;
    } else {
        a->mUnk_0c = 0;
    }
}

void func_0202c6c8(Unk020346f0C *a) {
    UnkStruct_020346f0 *p;
    u32 b = data_020f18ac->mUnk_60dc[0].mUnk_20;
    if (a->mUnk_14 == b) {
        return;
    }
    a->mUnk_14 = b;
    for (p = a->mUnk_00; p != 0; p = p->mUnk_490) {
        if (p->mUnk_418 & 0x10) {
            if (p->mUnk_4a0 == 1) {
                p->mUnk_664 = 0;
                p->mUnk_663 = 0;
            }
        }
    }
}
