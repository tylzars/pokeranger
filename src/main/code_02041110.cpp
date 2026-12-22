#include "main/code_02041110.h"
#include "main/code_020446f0.h"
#include "main/code_0204124c.h"

#pragma thumb on

int UnkStruct_020346f0::func_0204119c(Vec3 *b) {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    return func_020446f0(p->x - b->x, q->z - b->z);
}

int UnkStruct_020346f0::func_0204115c() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    return func_020446f0(p->x - mHomePosition.x, q->z - mHomePosition.z);
}

int UnkStruct_020346f0::func_02041110(Vec3 *b) {
    Vec3 c = mHomePosition;
    s32 r = GetHomeAreaExtent();
    if (b->x < c.x - r || b->x > c.x + r || b->z < c.z - r || b->z > c.z + r) {
        return 0;
    }
    return 1;
}
