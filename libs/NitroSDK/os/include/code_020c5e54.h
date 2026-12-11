#pragma once

#include "registers.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void OSi_FreeCartridgeBus(void);
void OSi_AllocateCartridgeBus(void);

#ifdef __cplusplus
}
#endif
