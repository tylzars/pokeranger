#pragma once

#include "types.h"
#include "code_020d0d28.h"

#ifdef __cplusplus
extern "C" {
#endif

void WMi_SetCallbackTable(u32 id, void (*callback)(void *));
s32 WM_Finish(void);

#ifdef __cplusplus
}
#endif
