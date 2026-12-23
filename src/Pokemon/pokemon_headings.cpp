#include "Pokemon/pokemon_headings.h"
#include "Math/wrap_radians.h"
#include "Player/player_position.h"

#pragma thumb on

s32 Pokemon::GetPlayerHeading() {
    s32 deltaZ = GetPosition()->z - GetPlayerPosition()->z;
    return WrapRadians(FX_Atan2(GetPosition()->x - GetPlayerPosition()->x, deltaZ));
}

s32 Pokemon::GetTargetHeading() {
    s32 deltaZ = GetPosition()->z - mTarget.z;
    return WrapRadians(FX_Atan2(GetPosition()->x - mTarget.x, deltaZ));
}
