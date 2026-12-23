#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void ExitTail(s32 status);
void exit(s32 status);
void abort(void);
s32 FflushAll(void);

#ifdef __cplusplus
}
#endif

extern s32 gLockOwnerThreadIds[9];
extern s32 gLockHoldCounts[9];
