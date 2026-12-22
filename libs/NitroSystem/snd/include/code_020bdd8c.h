#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 ArcReadFile(u32 fileId, void *buffer, u32 size, u32 offset);
u32 ArcGetFileSize(u32 fileId);

#ifdef __cplusplus
}
#endif
