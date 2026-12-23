#pragma once

#include "types.h"
#include "registers.h"
#include "reentrant_thread_mutex.h"
#include "sound_command_requests.h"
#include "thread_and_mutex_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void LockSoundMutex(void);
void UnlockSoundMutex(void);
void SND_Init(void);
BOOL IsCommandAvailable(void);
SNDCommand *AllocCommand(void);
void RequestCommandProc(void);
void InitPXI(void);
void PxiFifoCallback(u32 tag, u32 data);
s32 SND_CountWaitingCommand(void);

#ifdef __cplusplus
}
#endif

extern OSMutex sSndMutex;
