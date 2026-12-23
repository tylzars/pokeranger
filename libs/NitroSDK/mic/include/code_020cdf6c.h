#pragma once

#include "types.h"
#include "power_management_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

void DeletePostSleepCallback(PMSleepCallbackInfo *info);
void DeletePreSleepCallback(PMSleepCallbackInfo *info);
void AppendPostSleepCallback(PMSleepCallbackInfo *info);
void PrependPreSleepCallback(PMSleepCallbackInfo *info);

#ifdef __cplusplus
}
#endif
