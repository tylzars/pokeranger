#pragma once

#include "types.h"

class BgMgrBase;
class BgMgr;

extern u8 gBgMgrVtable[];
extern u8 gBgMgrBaseVtable[];

void DestructBgMgrBase(BgMgrBase *mgr);
void *DeleteBgMgrBase(BgMgrBase *mgr);
void DestructBgMgr(BgMgr *mgr);
void *DeleteBgMgr(BgMgr *mgr);
