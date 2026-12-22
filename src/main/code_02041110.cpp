#include "main/code_02041110.h"
#include "main/code_020446f0.h"
#include "main/code_0204124c.h"

#pragma thumb on

int UnkStruct_020346f0::func_02041110(Vec3 *b) {
    Vec3 c = mUnk_5f8;
    s32 r = func_0204124c();
    if (b->x < c.x - r || b->x > c.x + r || b->z < c.z - r || b->z > c.z + r) {
        return 0;
    }
    return 1;
}

int UnkStruct_020346f0::func_0204115c() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    return func_020446f0(p->x - mUnk_5f8.x, q->z - mUnk_5f8.z);
}

int UnkStruct_020346f0::func_0204119c(Vec3 *b) {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    return func_020446f0(p->x - b->x, q->z - b->z);
}
