#include "main/code_020414fc.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"

#pragma thumb on

s32 Pokemon::GetPlayerHeading() {
    s32 deltaZ = vfunc_08()->z - GetPlayerPosition()->z;
    return WrapRadians(FX_Atan2(vfunc_08()->x - GetPlayerPosition()->x, deltaZ));
}

s32 Pokemon::GetTargetHeading() {
    s32 deltaZ = vfunc_08()->z - mTarget.z;
    return WrapRadians(FX_Atan2(vfunc_08()->x - mTarget.x, deltaZ));
}
