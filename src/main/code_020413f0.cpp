#include "main/code_020413f0.h"
#include "main/code_0204307c.h"
#include "main/code_02042b68.h"
#include "main/code_0204487c.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "code_020c1b28.h"

#pragma thumb on

s32 Pokemon::GetPointHeading(Vec3 *point) {
    s32 deltaZ = GetPosition()->z - point->z;
    return WrapRadians(FX_Atan2(GetPosition()->x - point->x, deltaZ));
}

void Pokemon::TurnTowardPlayer() {
    s32 heading = GetPlayerHeading();
    s32 current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

void Pokemon::TurnTowardTarget() {
    s32 heading = GetTargetHeading();
    s32 current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

void Pokemon::TurnTowardHeading(s32 heading) {
    s32 current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

// TRUE when the heading is within the record's view angle.
BOOL Pokemon::IsHeadingInView(s32 heading) {
    s32 difference = ComputeTurnStep(mHeading, heading, 0x3243);
    s32 limit = GetSightAngle();
    if (difference < 0) {
        difference = -difference;
    }
    if (difference < limit) {
        return TRUE;
    }
    return FALSE;
}
