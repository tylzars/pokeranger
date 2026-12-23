#pragma once

#include "types.h"
#include "Sprite/billboard_anim_restart.h"
#include "Character/turning_and_obj_desc_load.h"

BOOL LoadBillboardObjDescs(CachedDataFileRef *fileRef, Billboard *billboard, const char *fileName,
                           const ObjDescName *entryNames, s32 count, ObjDescEntry **entries, u8 streamed);
