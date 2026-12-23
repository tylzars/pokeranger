#pragma once

#include "types.h"

class ObjSubMgr;

extern u32 gStagingWordCount;
extern ObjSubMgr *gObjSubMgr;
extern u32 gStagingWords[0x800];

void ClearBitMask(u32 *usedMask);
u32 *TakeStagingWords(u32 count);
