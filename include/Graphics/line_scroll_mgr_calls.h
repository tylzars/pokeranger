#pragma once

#include "types.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"

struct LineScrollMgr;

void SetupLineScrollSplit(LineScrollMgr *mgr, u32 layerMask, s32 speed, s32 frameCount, u32 priority);
void StartLineScrollWave(LineScrollMgr *mgr, u32 layerMask, s32 amplitude, s32 frequencyShift, s32 speed,
                         s32 offsetLimit, u32 priority);
BOOL IsLineScrollLayerAffine(LineScrollMgr *mgr, s32 layer);
void SetLineScrollEnabled(LineScrollMgr *mgr, BOOL enabled);
void UpdateLineScrolls(LineScrollMgr *mgr);
void UpdateLineScrollSplit(LineScrollMgr *mgr, s32 layer);
void UpdateLineScrollWave(LineScrollMgr *mgr, s32 layer);
