#pragma once

#include "types.h"
#include "power_management_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 PM_GetBackLight(u32 *top, u32 *bottom);
u32 PM_SetAmp(u32 status);
u32 PM_ForceToPowerOff(void);
u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg);

#ifdef __cplusplus
}
#endif
