#pragma once

#include "types.h"
#include "code_020d23c4.h"
#include "code_020d2128.h"
#include "code_020d2668.h"
#include "code_020d2858.h"

// Declared here until the code that defines them is added.
#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif

extern u32 gSupportedGameCodes[11];

BOOL IsSupportedGameCode(void);
BOOL IsSupportedCartridge(void);
u32 func_0209ae50(void);
BOOL func_0209ade8(u8 *dest, s32 size);
