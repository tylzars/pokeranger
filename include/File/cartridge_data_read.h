#pragma once

#include "types.h"
#include "cartridge_access_and_detection.h"
#include "cartridge_init_and_removal_handling.h"

extern u32 gSupportedGameCodes[11];

BOOL IsSupportedGameCode(void);
BOOL IsSupportedCartridge(void);
u32 GetCartridgeDataSize(void);
BOOL ReadCartridgeData(u8 *dest, s32 size);
