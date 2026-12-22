#pragma once

#include "types.h"
#include "code_020bfaf0.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL OpenFileStrm(NNSSndStrmPlayer *player, u32 fileId);
void SetStrmSourceFuncs(NNSSndStrmPlayer *player, u32 fileId);

#ifdef __cplusplus
}
#endif
