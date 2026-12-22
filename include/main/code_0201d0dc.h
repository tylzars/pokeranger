#pragma once

#include "types.h"
#include "main/code_0201d38c.h"

// On release the handle of the same BG with the highest priority, then lowest rank, takes over.
void DeactivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle);
void ActivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle);
