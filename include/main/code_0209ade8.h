#pragma once

#include "types.h"
#include "code_020d23c4.h"
#include "code_020d2128.h"
#include "code_020d2668.h"
#include "code_020d2858.h"

extern u32 gSupportedGameCodes[11];

BOOL IsSupportedGameCode(void);
BOOL IsSupportedCartridge(void);
u32 GetCartridgeDataSize(void);
BOOL ReadCartridgeData(u8 *dest, s32 size);
