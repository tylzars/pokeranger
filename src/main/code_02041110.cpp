#include "main/code_02041110.h"
#include "main/unk_types.h"
#include "main/code_020446f0.h"
#include "main/code_0204124c.h"

#pragma thumb on

int func_02041110(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 c = a->mUnk_5f8;
    s32 r = func_0204124c(a);
    if (b->x < c.x - r || b->x > c.x + r || b->z < c.z - r || b->z > c.z + r) {
        return 0;
    }
    return 1;
}

int func_0204115c(UnkStruct_020346f0 *a) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    return func_020446f0(p->x - a->mUnk_5f8.x, q->z - a->mUnk_5f8.z);
}

int func_0204119c(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    return func_020446f0(p->x - b->x, q->z - b->z);
}
