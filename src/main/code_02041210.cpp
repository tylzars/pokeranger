#include "main/code_02041210.h"
#include "main/code_020446f0.h"
#include "main/code_02044934.h"

#pragma thumb on

int func_02041210(UnkStruct_020346f0 *a) {
    Vec3 *b = a->vfunc_76();
    Vec3 *c = func_02044934();
    Vec3 *d = a->vfunc_76();
    Vec3 *e = func_02044934();
    return func_020446f0(b->x - c->x, d->z - e->z);
}
