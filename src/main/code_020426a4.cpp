#include "main/code_020426a4.h"
#include "main/code_02042ab4.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_020426a4() {
    Unk0206a318C b;
    Vec3 c;
    Vec3 d;
    func_020b1468(&c, 0, func_02042ab4(), 10);
    d = *vfunc_76();
    func_0203ff9c(&b, this, 0x7f, &d, 0, &c, 0xffff);
}
