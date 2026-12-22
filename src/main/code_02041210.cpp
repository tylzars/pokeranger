#include "main/code_02041210.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"

#pragma thumb on

int UnkStruct_020346f0::func_02041210() {
    Vec3 *b = vfunc_76();
    Vec3 *c = func_02044934();
    Vec3 *d = vfunc_76();
    Vec3 *e = func_02044934();
    return func_020446f0(b->x - c->x, d->z - e->z);
}
