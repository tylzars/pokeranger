#pragma once

#include "registers.h"
#include "types.h"
#include "code_020c6f30.h"
#include "sound_command_requests.h"
#include "thread_and_mutex_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void SND_Init(void);
u32 IsCommandAvailable(void);
SNDCommand *AllocCommand(void);
void RequestCommandProc(void);
void InitPXI(void);
void PxiFifoCallback(u32 tag, u32 data);
s32 SND_CountWaitingCommand(void);

#ifdef __cplusplus
}
#endif

extern OSMutex sSndMutex;
