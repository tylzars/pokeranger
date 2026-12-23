#pragma once

#include "types.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Character/character_mgr.h"
#include "Pokemon/hit_rate.h"

s32 ComputeLength2D(s32 sideX, s32 sideZ);
s32 ComputeTurnStep(s32 fromAngle, s32 toAngle, s32 maxStep);
Vec3 GetAngleVector(s32 angle);

extern s32 gFacingHeadings[];

s32 GetFacingHeading(s32 facing);
s32 GetPokemonHeadingQuadrant(s32 heading);

s32 RemapKind(s32 kind);

BOOL IsPointNearView(Vec3 *point, s32 margin);
