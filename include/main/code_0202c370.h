#pragma once

#include "types.h"

extern u8 gBgMgrVtable[];
extern u8 gBgMgrBaseVtable[];

void DestructBgMgrBase(void *mgr);
void *DeleteBgMgrBase(void *mgr);
void DestructBgMgr(void *mgr);
void *DeleteBgMgr(void *mgr);
