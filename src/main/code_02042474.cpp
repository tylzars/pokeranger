#include "main/code_02042474.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void func_02042474(UnkStruct_020346f0 *a) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    Vec3 *r = a->vfunc_76();
    Vec3 b;
    Unk0206a318C c;
    Unk0206a318C d;
    Unk0206a318C e;
    func_020b1468(&b, p->x, q->y, r->z + 0x400);
    if (func_02042e0c(a) != 0) {
        func_0203ff9c(&c, a, 0xfd, &b, 0, 0, 0xffff);
    } else if (func_02042e24(a) != 0) {
        func_0203ff9c(&d, a, 0xfb, &b, 0, 0, 0xffff);
    } else {
        func_0203ff9c(&e, a, 0xfc, &b, 0, 0, 0xffff);
    }
}
