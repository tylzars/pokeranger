#pragma once

#include "types.h"
#include "power_management_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

void DeletePostSleepCallback(PMSleepCallbackInfo *a);
void DeletePreSleepCallback(PMSleepCallbackInfo *a);
void AppendPostSleepCallback(PMSleepCallbackInfo *a);
void PrependPreSleepCallback(PMSleepCallbackInfo *a);

#ifdef __cplusplus
}
#endif
