#pragma once

#include "types.h"
#include "main/code_0206450c.h"

CachedDataFileRef *CreateEmptyDataFileRef(CachedDataFileRef *ref, const void *size, s32 flags);
CachedDataFileRef *LoadDataFileRef(CachedDataFileRef *ref, const void *path);
