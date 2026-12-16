#include "main/code_02041a28.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void func_02041a28(UnkStruct_020346f0 *a, int b) {
    if (b) {
        Vec3 *q = a->vfunc_76();
        Vec3 v;
        Unk0206a318C t;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        v.z = v.z + 0x200;
        func_0203ff9c(&t, a, 215, &v, 0, 0, 0xffff);
    } else {
        func_0206bd20((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), 215, (s32) a);
    }
}
