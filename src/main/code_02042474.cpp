#include "main/code_02042474.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02042474() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    Vec3 *r = vfunc_76();
    Vec3 b;
    Unk0206a318C c;
    Unk0206a318C d;
    Unk0206a318C e;
    func_020b1468(&b, p->x, q->y, r->z + 0x400);
    if (func_02042e0c() != 0) {
        func_0203ff9c(&c, this, 0xfd, &b, 0, 0, 0xffff);
    } else if (func_02042e24() != 0) {
        func_0203ff9c(&d, this, 0xfb, &b, 0, 0, 0xffff);
    } else {
        func_0203ff9c(&e, this, 0xfc, &b, 0, 0, 0xffff);
    }
}
