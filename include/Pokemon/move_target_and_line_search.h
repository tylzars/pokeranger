#pragma once

#include "types.h"
#include "Pokemon/pokemon.h"

Vec3 PickOffViewPoint(Pokemon *actor);

Vec3 GetFocusPosition(Pokemon *object);

BOOL FindLineEndInSight(Pokemon *character, Vec3 *outPosition, s32 *outHeading, s32 *outDistance);
Vec3 GetPointPastFocus(Pokemon *pokemon);
Vec3 PickWanderPoint(Pokemon *character);
void PickMoveTarget(Pokemon *pokemon);
