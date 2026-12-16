#include "main/code_020414fc.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"

#pragma thumb on

s32 func_020414fc(UnkStruct_020346f0 *a) {
    s32 b = a->vfunc_76()->z - a->mUnk_690;
    return func_0204487c(func_020c1b28(a->vfunc_76()->x - a->mUnk_688, b));
}

s32 func_02041540(UnkStruct_020346f0 *a) {
    s32 b = a->vfunc_76()->z - func_02044934()->z;
    return func_0204487c(func_020c1b28(a->vfunc_76()->x - func_02044934()->x, b));
}
