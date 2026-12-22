#pragma once

#include "types.h"
#include "code_020d23c4.h"

#ifdef __cplusplus
extern "C" {
#endif

u16 ReadAgbMakerCode(void);
u16 GetAgbMakerCode(void);
u32 ReadAgbIdWord(void);
u32 GetAgbIdWord(void);
BOOL CTRDGi_IsAgbCartridgeAtInit(void);
s32 IsAgbCartridgeExisting(void);

#ifdef __cplusplus
}
#endif
