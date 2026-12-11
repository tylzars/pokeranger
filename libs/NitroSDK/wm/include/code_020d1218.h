#pragma once

#include "types.h"
#include "code_020c6950.h"
#include "code_020d0d28.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 WM_Init(void *wmSysBuf, u16 dmaNo);
u16 WM_GetNextTgid(void);
u16 WM_GetDispersionScanPeriod(void);
u16 WM_GetDispersionBeaconPeriod(void);

#ifdef __cplusplus
}
#endif
