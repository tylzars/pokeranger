#include "main/code_02039ed8.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_020411d0.h"
#include "main/code_0203fcf4.h"

// Only faces the target; returns the warp state until near.
u16 Pokemon::AdvanceFacingMove(Vec3 *move, int speed) {
    mHeading = GetTargetHeading();
    FaceHeading();
    if (GetTargetDistance() < speed * 2) {
        return GetRestState();
    }
    return POKEMON_STATE_WARP;
}
