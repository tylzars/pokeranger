#pragma once

#include "types.h"

struct Obj;
class ObjMgrBase;

ObjMgrBase *GetObjMgr(Obj *obj);
void FreeBit(u32 *usedMask, s32 bit);
s32 AllocBit(u32 *usedMask);
