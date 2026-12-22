#pragma once

#include "types.h"
#include "code_020bd920.h"
#include "code_020bd650.h"

extern NNSSndStrmChannel sStrmChannel[16];

#ifdef __cplusplus
extern "C" {
#endif

void func_020bd43c(NNSSndStrm *stream);
void func_020bd490(NNSSndStrm *stream, s32 status);

#ifdef __cplusplus
}
#endif
