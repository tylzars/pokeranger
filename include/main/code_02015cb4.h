#pragma once

#include "types.h"
#include "main/code_02017a30.h"

void UpdateFollowSpacing(Party *party);
void UpdateTrailTargets(Party *party);
s32 func_02016284(Party *a, s32 b, Vec3 *c);
s32 func_02016298(Party *a, s32 b, Vec3 *c);
s32 GetFollowPosition(Party *party, s32 member, Vec3 *output, u8 d, u8 e, u8 f);
void ResetTrail(Party *party);
s32 GetTrailLength(Party *party);
void AddTrailPoint(Party *party, Vec3 *position, s32 c, s32 d, u8 e);
void func_02016ea4(Party *party);
s32 func_02016ed4(Party *party);
void func_02016efc(Party *party, s32 value);
