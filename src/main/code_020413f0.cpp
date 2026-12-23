#include "main/code_020413f0.h"
#include "main/code_0204307c.h"
#include "main/code_02042b68.h"
#include "main/code_0204487c.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "code_020c1b28.h"

#pragma thumb on

int UnkStruct_020346f0::GetPointHeading(Vec3 *point) {
    s32 deltaZ = vfunc_76()->z - point->z;
    return WrapRadians(FX_Atan2(vfunc_76()->x - point->x, deltaZ));
}

void UnkStruct_020346f0::TurnTowardPlayer() {
    int heading = GetPlayerHeading();
    int current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

void UnkStruct_020346f0::TurnTowardTarget() {
    int heading = GetTargetHeading();
    int current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

void UnkStruct_020346f0::TurnTowardHeading(int heading) {
    int current = mHeading;
    if (heading != current) {
        mHeading = WrapRadians(current + ComputeTurnStep(current, heading, GetTurnSpeed()));
        FaceHeading();
    }
}

// TRUE when the heading is within the record's view angle.
int UnkStruct_020346f0::IsHeadingInView(int heading) {
    int difference = ComputeTurnStep(mHeading, heading, 0x3243);
    int limit = GetSightAngle();
    if (difference < 0) {
        difference = -difference;
    }
    if (difference < limit) {
        return TRUE;
    }
    return FALSE;
}
