#pragma once

#include "types.h"

class Character;
#include "main/code_02066e28.h"
#include "main/code_02067cf4.h"
#include "main/code_02067a20.h"
#include "main/code_020346f0.h"

void SpawnCurveBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *start, Vec3 *end, Character *owner,
                          s32 typeBits, u16 hitMask, s32 lifetime, s32 strength);
