#pragma once

#include "types.h"
#include "file_archive_access_2.h"
#include "clock_chip_access.h"

#ifdef __cplusplus
extern "C" {
#endif

RTCResult RTC_GetDateAsync(RTCDate *date, RTCCallback callback, void *arg);

#ifdef __cplusplus
}
#endif
