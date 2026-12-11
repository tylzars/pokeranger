#pragma once

#include "types.h"
#include "code_020c9fc4.h"

typedef u32 (*CARDPulledOutCallback)(void);

#ifdef __cplusplus
extern "C" {
#endif

void CARDi_PulledOutCallback(u32 tag, u32 data);
void CARD_InitPulledOutCallback(void);

#ifdef __cplusplus
}
#endif
