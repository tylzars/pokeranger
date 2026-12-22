#pragma once

#include "types.h"
#include "code_020bfaf0.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 ReadMemoryStrm(NNSSndStrmPlayer *player, void *dest, u32 size, u32 position);

#ifdef __cplusplus
}
#endif
