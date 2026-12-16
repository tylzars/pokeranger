#include "main/code_02042518.h"
#include "main/unk_types.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"

#pragma thumb on

void func_02042518(UnkStruct_020346f0 *a) {
    Vec3 e;
    Vec3 p;
    Unk0206a318C o;
    Vec3 *t;
    func_020b1468(&e, 0, func_02042ab4(a), 8);
    t = a->vfunc_76();
    p.x = t->x;
    p.y = t->y;
    p.z = t->z;
    func_0203ff9c(&o, a, 0x7d, &p, 0, &e, 0xffff);
}

void func_02042568(UnkStruct_020346f0 *a) {
    Vec3 e;
    Vec3 p;
    Unk0206a318C o;
    Vec3 *t;
    s32 r;
    if (a->mUnk_626 != 0 && a->mUnk_65d != 0) {
        r = func_02042a5c(a);
    } else {
        r = func_02042ab4(a);
    }
    func_020b1468(&e, 0, r, 4);
    t = a->vfunc_76();
    p.x = t->x;
    p.y = t->y;
    p.z = t->z;
    func_0203ff9c(&o, a, 0x111, &p, 0, &e, 0xffff);
}
