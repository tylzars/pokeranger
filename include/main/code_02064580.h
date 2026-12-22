#pragma once

#include "types.h"
#include "main/code_02064648.h"
#include "main/code_0206450c.h"

Unk0206450c *CreateEmptyDataFile(UnkStruct_02064648 *cache, u32 size, s32 flags);
Unk0206450c *FindOrLoadDataFile(UnkStruct_02064648 *cache, const char *path);
