#pragma once

#include "types.h"
#include "code_020bdd10.h"

#ifdef __cplusplus
extern "C" {
#endif

void GetArcFileId(FSFileID *fileIdOut);
void *ArcGetFileAddress(u32 fileId);

#ifdef __cplusplus
}
#endif
