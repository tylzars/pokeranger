#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020054e0.h"

BOOL LoadBillboardObjDescs(CachedDataFileRef *fileRef, Billboard *billboard, const void *fileName,
                           const Unk020054e0B *entryNames, s32 count, ObjDescEntry **entries, u8 streamed);
