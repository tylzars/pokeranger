#pragma once

#include "types.h"

extern u32 sChannelLock;

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_SndInitResourceMgr(void);
void NNS_SndFreeAlarm(s32 alarm);
s32 NNS_SndAllocAlarm(void);
void NNS_SndUnlockCapture(u32 captures);

#ifdef __cplusplus
}
#endif
