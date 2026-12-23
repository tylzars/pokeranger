#pragma once

#include "types.h"

struct LineScrollMgr;

void CloseLineScrollSplit(LineScrollMgr *mgr, u32 layerMask);
void OpenLineScrollSplit(LineScrollMgr *mgr, u32 layerMask);
