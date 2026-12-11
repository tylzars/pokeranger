#pragma once

#include "registers.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void CARDi_SendtoPxi(u32 data, u32 wait);
void CARD_TerminateForPulledOut(void);

#ifdef __cplusplus
}
#endif
