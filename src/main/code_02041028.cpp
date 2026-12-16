#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_020b132c.h"

Vec3 func_02041028(UnkStruct_020346f0 *a, int b) {
    Vec3 c;
    Vec3 d;
    Vec3 e;

    c = *a->vfunc_76();
    d = func_02041078(a, b);
    e = d;
    func_020b1434(&c, &e);
    return c;
}
