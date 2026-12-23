#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void *OS_GetDTCMAddress(void);
void OS_SetProtectionRegion1(u32 a);
void OS_SetProtectionRegion2(u32 a);
void OSi_ExceptionHandler(void);

#ifdef __cplusplus
}
#endif
