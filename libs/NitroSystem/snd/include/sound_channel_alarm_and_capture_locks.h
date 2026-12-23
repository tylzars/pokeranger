#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_SndInitResourceMgr(void);
void NNS_SndFreeAlarm(s32 alarm);
s32 NNS_SndAllocAlarm(void);
void NNS_SndUnlockCapture(u32 captures);
void NNS_SndUnlockChannel(u32 channels);
BOOL NNS_SndLockChannel(u32 channels);

#ifdef __cplusplus
}
#endif

extern u32 sChannelLock;
