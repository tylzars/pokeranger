#pragma once

#include "types.h"
#include "main/code_0209b054.h"
#include "main/code_0209b0fc.h"

void IncrementMapPointIndex(ScriptMgr *mgr);
void ClearMapPoints(ScriptMgr *mgr);
s32 PushMapPointAtPosition(ScriptMgr *mgr, Vec3 position, s32 offsetX, s32 offsetZ, s32 mapId, s32 threadNo);
s32 PushMapPoint(ScriptMgr *mgr, s32 mapX, s32 mapZ, s32 mapId, s32 threadNo);
