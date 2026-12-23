#pragma once

#include "types.h"
#include "power_management_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

void PMi_CallCallbackAndUnlock(u32 result);
void PMi_DummyCallback(u32 result, void *arg);
void PMi_WaitBusy(void);
BOOL PMi_Lock(void);

#ifdef __cplusplus
}
#endif
