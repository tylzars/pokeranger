#pragma once

#include "types.h"
#include "clock_chip_access_2.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 RTC_GetTimeAsync(void *time, void (*callback)(s32 time), s32 arg);

#ifdef __cplusplus
}
#endif
