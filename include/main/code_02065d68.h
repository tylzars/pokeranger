#pragma once

#include "types.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"

struct LineScrollMgr;

void SetupLineScrollSplit(LineScrollMgr *mgr, u32 layerMask, s32 speed, s32 frameCount, s32 priority);
void StartLineScrollWave(LineScrollMgr *mgr, u32 layerMask, s32 amplitude, s32 frequencyShift, s32 speed,
                         s32 offsetLimit, s32 priority);
s32 IsLineScrollLayerAffine(LineScrollMgr *mgr, s32 layer);
void SetLineScrollEnabled(LineScrollMgr *mgr, s32 enabled);
void UpdateLineScrolls(LineScrollMgr *mgr);
void UpdateLineScrollSplit(LineScrollMgr *mgr, s32 layer);
void UpdateLineScrollWave(LineScrollMgr *mgr, s32 layer);
LineScrollMgr *InitLineScroll(LineScrollMgr *mgr);
