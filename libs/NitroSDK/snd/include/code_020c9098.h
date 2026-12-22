#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void LockSoundMutex(void);
void UnlockSoundMutex(void);

#ifdef __cplusplus
}
#endif
