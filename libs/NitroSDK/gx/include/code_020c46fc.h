#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void GX_BeginLoadOBJExtPltt(void);
void GX_EndLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GX_BeginLoadBGExtPltt(void);

#ifdef __cplusplus
}
#endif
