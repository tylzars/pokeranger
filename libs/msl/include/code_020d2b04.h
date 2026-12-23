#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void ExitTail(s32 a);
void exit(s32 a);
void abort(void);
s32 FflushAll(void);

#ifdef __cplusplus
}
#endif
extern s32 gLockOwnerThreadIds[9];

extern s32 gLockHoldCounts[9];
