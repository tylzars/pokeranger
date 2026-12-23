#pragma once

#include "types.h"
#include "main/code_02003e88.h"
#include "main/code_020b132c.h"

Vec3 GetUnchangedTidePoint(void *mapSpecial, Vec3 *position);
void NopMapSpecialSlowDownScroll();
s32 GetPlayerVecLength(Vec3 *vector);
void SetPlayerVecDifference(Vec3 *dest, Vec3 *from, Vec3 *amount);
void SetScaledPlayerVec(Vec3 *dest, Vec3 *source, s32 scale);
void CopyPlayerMoveVec(Vec3 *dest, Vec3 *source);
s32 GetPlayerVecDotProduct(Vec3 *left, Vec3 *right);
void CopyPlayerVelocity(Vec3 *dest, Vec3 *source);
