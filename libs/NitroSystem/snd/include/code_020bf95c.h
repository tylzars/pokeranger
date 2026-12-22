#pragma once

#include "types.h"
#include "code_020bfaf0.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL OpenMemoryStrm(NNSSndStrmPlayer *player, u32 fileId);
void StopFileStrm(NNSSndStrmPlayer *player);

#ifdef __cplusplus
}
#endif
