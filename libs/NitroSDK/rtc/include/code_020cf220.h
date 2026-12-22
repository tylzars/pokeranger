#pragma once

#include "types.h"
#include "clock_chip_access.h"
#include "clock_chip_access_2.h"
#include "code_020cf338.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 GetDateAndTime(void *a, void *b);
s32 GetDateAndTimeAsync(void *a, void *b, void (*c)(s32), s32 d);
s32 GetTime(void *a);

#ifdef __cplusplus
}
#endif
