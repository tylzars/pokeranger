#include "main/code_020414fc.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"

#pragma thumb on

s32 UnkStruct_020346f0::GetPlayerHeading() {
    s32 deltaZ = vfunc_76()->z - GetPlayerPosition()->z;
    return WrapRadians(FX_Atan2(vfunc_76()->x - GetPlayerPosition()->x, deltaZ));
}

s32 UnkStruct_020346f0::GetTargetHeading() {
    s32 deltaZ = vfunc_76()->z - mTarget.z;
    return WrapRadians(FX_Atan2(vfunc_76()->x - mTarget.x, deltaZ));
}
