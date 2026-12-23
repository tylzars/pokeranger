#pragma once

#include "types.h"
#include "power_management_commands.h"
#include "sound_command_requests.h"

#ifdef __cplusplus
extern "C" {
#endif

void EndSleep(void);
void BeginSleep(void *arg);
void NNS_SndMain(void);
void NNS_SndInit(void);

#ifdef __cplusplus
}
#endif
