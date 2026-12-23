#pragma once

#include "types.h"
#include "registers.h"

#ifdef __cplusplus
extern "C" {
#endif

void GXx_SetMasterBrightness_(vu16 *reg, s32 brightness);
void GXS_SetGraphicsMode(u32 bgMode);
void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0As);
void GX_DispOn(void);
void GX_DispOff(void);

#ifdef __cplusplus
}
#endif

extern u16 gDispOn;
extern u32 GXi_DmaId;
extern u16 gVramLockId;
extern u16 gSavedDispMode;
