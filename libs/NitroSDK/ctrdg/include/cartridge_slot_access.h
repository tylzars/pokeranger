#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void CTRDGi_InitCommon(void);
void CTRDG_TerminateForPulledOut(void);

#ifdef __cplusplus
}
#endif

extern u16 CTRDGi_Work[2];
