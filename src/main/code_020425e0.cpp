#include "main/code_020425e0.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02042654() {
    Unk0206a318C b;
    Vec3 c;
    Vec3 d;
    func_020b1468(&c, 0, func_02042ab4(), 7);
    d = *vfunc_76();
    func_0203ff9c(&b, this, 0x78, &d, 0, &c, 0xffff);
}

void UnkStruct_020346f0::func_020425e0() {
    Unk0206a318C b;
    Vec3 c;
    Vec3 d;
    s32 e;
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        e = func_02042a5c();
    } else {
        e = func_02042ab4();
    }
    func_020b1468(&c, 0, e, 4);
    d = *vfunc_76();
    func_0203ff9c(&b, this, 0x7a, &d, 0, &c, 0xffff);
}
