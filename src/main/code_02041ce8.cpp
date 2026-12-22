#include "main/code_02041ce8.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02041ce8() {
    Vec3 b;
    Vec3 c;
    Unk0206a318C d;
    Unk0206a318C e;
    Unk0206a318C f;
    func_020b1468(&b, 0, 0, 8);
    c = *vfunc_76();
    if (func_02042e0c() != 0) {
        func_0203ff9c(&d, this, 0x138, &c, 0, &b, 0xffff);
    } else if (func_02042e24() != 0) {
        func_0203ff9c(&e, this, 0x136, &c, 0, &b, 0xffff);
    } else {
        func_0203ff9c(&f, this, 0x137, &c, 0, &b, 0xffff);
    }
}
