#pragma once

#include "types.h"
#include "main/code_020698d4.h"
#define EFFECT_AXIS_Y 1
#define EFFECT_AXIS_Z 2
#include "main/code_0206d444.h"

void SetEffectScaleBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *scale);
s32 GetEffectScaleXBySerial(EffectMgr *manager, EffectHandle *handle);
s32 GetEffectAxisScaleBySerial(EffectMgr *manager, EffectHandle *handle, s32 axis);
s32 GetEffectScaleYBySerial(EffectMgr *manager, EffectHandle *handle);
s32 GetEffectScaleZBySerial(EffectMgr *manager, EffectHandle *handle);
void SetEffectAlphaMaxBySerial(EffectMgr *manager, EffectHandle *handle, s32 alpha);
void SetEffectHiddenBySerial(EffectMgr *manager, EffectHandle *handle, BOOL hidden);
