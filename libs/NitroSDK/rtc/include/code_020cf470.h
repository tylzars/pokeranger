#pragma once

#include "types.h"
#include "clock_chip_access.h"

#ifdef __cplusplus
extern "C" {
#endif

void RTC_Init(void);

#ifdef __cplusplus
}
#endif

extern RTCWork rtcWork;
