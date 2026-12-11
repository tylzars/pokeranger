#pragma once

#include "types.h"
#include "power_management_commands.h"
#include "code_020ce710.h"

#ifdef __cplusplus
extern "C" {
#endif

void PMi_CallCallbackAndUnlock(u32 result);
void PMi_DummyCallback(u32 result, void *arg);
void PMi_WaitBusy(void);
s32 PMi_Lock(void);

#ifdef __cplusplus
}
#endif
