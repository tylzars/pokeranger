#pragma once

#include "types.h"
#include "clock_chip_access.h"
#include "clock_chip_access_2.h"
#include "code_020cf338.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 GetDateAndTime(void *date, void *time);
s32 GetDateAndTimeAsync(void *date, void *time, RTCCallback callback, void *callbackArg);
s32 GetTime(void *time);

#ifdef __cplusplus
}
#endif
