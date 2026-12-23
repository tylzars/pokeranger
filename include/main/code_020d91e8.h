#pragma once

#include "types.h"

extern "C" void SwiWriteByte(u8 *byte);
extern "C" u8 SwiReadByte();

s32 CloseSwiStream();
s32 WriteSwiBytes(s32 stream, u8 *buffer, u32 *count);
s32 ReadSwiLine(s32 stream, u8 *buffer, u32 *count);
u8 *ReadPackedUnsigned(u8 *data, u32 *out);
u8 *ReadPackedSigned(u8 *data, s32 *out);
