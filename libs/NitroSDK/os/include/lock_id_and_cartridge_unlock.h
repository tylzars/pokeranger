#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 OS_GetLockID(void);
s32 OS_UnLockCartridge(u16 a);

#ifdef __cplusplus
}
#endif
