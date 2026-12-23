#pragma once

#include "types.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_stop_by_serial.h"
#include "Character/character_handle_set.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Math/sin_cos.h"

void ComputeCurveBeamPoint(s32 progress, s32 fraction, Vec3 *point);
void UpdateJaggedBeamEffect(PolygonEffect *effect);
void TurnJaggedBeam(PolygonEffect *effect);
void UpdateRepeatingParticleEffect(PolygonEffect *effect);
void UpdateParticleEffect(PolygonEffect *effect);
void UpdateCurveBeamEffect(PolygonEffect *effect);
void UpdatePolygonEffectLifeTimer(PolygonEffect *effect);
char *BuildPolygonEffectPath(char *path, const char *name);
