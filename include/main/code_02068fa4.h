#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"
#include "main/code_02007818.h"
#include "main/code_02066e28.h"

extern s16 gSinCosTable[];

extern "C" s32 _u32_div_f(s32 a, s32 b);
void ComputeCurveBeamPoint(s32 progress, s32 fraction, Vec3 *point);
void UpdateJaggedBeamEffect(PolygonEffect *effect);
void TurnJaggedBeam(PolygonEffect *effect);
void UpdateRepeatingParticleEffect(PolygonEffect *effect);
void UpdateParticleEffect(PolygonEffect *effect);
void UpdateCurveBeamEffect(PolygonEffect *effect);
void UpdatePolygonEffectLifeTimer(PolygonEffect *effect);
char *BuildPolygonEffectPath(char *path, const char *name);
