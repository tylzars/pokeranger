#include "main/code_020414fc.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"

#pragma thumb on

s32 UnkStruct_020346f0::func_02041540() {
    s32 b = vfunc_76()->z - func_02044934()->z;
    return func_0204487c(func_020c1b28(vfunc_76()->x - func_02044934()->x, b));
}

s32 UnkStruct_020346f0::func_020414fc() {
    s32 b = vfunc_76()->z - mUnk_690;
    return func_0204487c(func_020c1b28(vfunc_76()->x - mUnk_688, b));
}
