#include "Pokemon/pokemon_turn.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/turn_speed.h"
#include "Math/wrap_radians.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/pokemon_headings.h"
#include "fixed_arctangent.h"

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
