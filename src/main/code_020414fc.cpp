#include "main/code_020414fc.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"

#pragma thumb on

s32 UnkStruct_020346f0::GetPlayerHeading() {
    s32 deltaZ = vfunc_76()->z - func_02044934()->z;
    return func_0204487c(func_020c1b28(vfunc_76()->x - func_02044934()->x, deltaZ));
}

s32 UnkStruct_020346f0::GetTargetHeading() {
    s32 deltaZ = vfunc_76()->z - mTargetZ;
    return func_0204487c(func_020c1b28(vfunc_76()->x - mTargetX, deltaZ));
}
