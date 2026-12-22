#pragma once

#include "types.h"
#include "code_020d0988.h"
#include "code_020d1864.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 SetMPDataToPortEx(WirelessMessageCallback a, void *b, void *c, u16 d, u16 e, u16 f, u16 g);
s32 StartMPEx(WirelessMessageCallback a, void *b, s32 c, void *d, u16 e, u16 f, u16 g, u32 h, u32 i, u32 j, u32 k);
s32 MeasureChannel(WirelessMessageCallback a, u16 b, u16 c, u16 d, u16 e);

#ifdef __cplusplus
}
#endif
