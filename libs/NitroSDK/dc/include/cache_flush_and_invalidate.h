#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_FlushRange(const void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void IC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreAll(void);
void DC_FlushAll(void);
void DC_WaitWriteBufferEmpty(void);
void IC_InvalidateAll(void);
void InvalidateEntireDataCache(void);

#ifdef __cplusplus
}
#endif
