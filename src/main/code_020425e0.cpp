#include "main/code_020425e0.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void func_02042654(UnkStruct_020346f0 *a) {
    Unk0206a318C b;
    Vec3 c;
    Vec3 d;
    func_020b1468(&c, 0, func_02042ab4(a), 7);
    d = *a->vfunc_76();
    func_0203ff9c(&b, a, 0x78, &d, 0, &c, 0xffff);
}

void func_020425e0(UnkStruct_020346f0 *a) {
    Unk0206a318C b;
    Vec3 c;
    Vec3 d;
    s32 e;
    if (a->mUnk_626 != 0 && a->mUnk_65d != 0) {
        e = func_02042a5c(a);
    } else {
        e = func_02042ab4(a);
    }
    func_020b1468(&c, 0, e, 4);
    d = *a->vfunc_76();
    func_0203ff9c(&b, a, 0x7a, &d, 0, &c, 0xffff);
}
