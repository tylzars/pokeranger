#pragma once

#include "types.h"
#include "code_020d5044.h"
#include "code_020d5ef4.h"

void RoundDecimal(DecimalDigits *number, s32 keep);

u8 *FormatInteger(s32 value, u8 *bufferEnd, FmtSpec spec);
u8 *FormatLongLong(s64 value, u8 *bufferEnd, FmtSpec spec);

u8 *FormatHexDouble(double value, u8 *bufferEnd, FmtSpec spec);

u8 *FormatDouble(double value, u8 *bufferEnd, FmtSpec spec);
