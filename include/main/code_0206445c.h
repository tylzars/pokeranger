#pragma once

#include "types.h"
#include "main/code_0206450c.h"

CachedDataFileRef *CreateEmptyDataFileRef(CachedDataFileRef *ref, u32 size, s32 flags);
CachedDataFileRef *LoadDataFileRef(CachedDataFileRef *ref, const char *path);
