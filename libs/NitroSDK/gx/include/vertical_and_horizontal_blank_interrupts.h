#pragma once

#include "types.h"
#include "registers.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 GX_VBlankIntr(s32 enable);
u32 GX_HBlankIntr(s32 enable);

#ifdef __cplusplus
}
#endif
