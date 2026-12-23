#pragma once

#include "types.h"
#include "code_020d0988.h"
#include "code_020d1864.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 SetMPDataToPortEx(WirelessMessageCallback callback, void *b, void *data, u16 size, u16 aidBits, u16 port, u16 g);
s32 StartMPEx(WirelessMessageCallback callback, void *recvBuffer, s32 recvSize, void *sendBuffer, u16 sendSize,
              u16 csOff, u16 g, u32 h, u32 i, u32 j, u32 k);
s32 MeasureChannel(WirelessMessageCallback callback, u16 b, u16 c, u16 channel, u16 e);

#ifdef __cplusplus
}
#endif
