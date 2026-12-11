#pragma once

#include "types.h"

typedef void (*MIDmaCallback)(void *arg);

#ifdef __cplusplus
extern "C" {
#endif

void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif
