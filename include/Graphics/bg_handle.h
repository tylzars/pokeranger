#pragma once

#include "types.h"
#include "Graphics/bg_handle_table_add_remove.h"

// On release the handle of the same BG with the highest priority, then lowest rank, takes over.
void DeactivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle);
void ActivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle);
