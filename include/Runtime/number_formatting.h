#pragma once

#include "types.h"
#include "print_format_specifier_parsing.h"
#include "double_to_decimal_digits.h"

void RoundDecimal(DecimalDigits *number, s32 keep);

u8 *FormatInteger(s32 value, u8 *bufferEnd, FmtSpec spec);
u8 *FormatLongLong(s64 value, u8 *bufferEnd, FmtSpec spec);

u8 *FormatHexDouble(double value, u8 *bufferEnd, FmtSpec spec);

u8 *FormatDouble(double value, u8 *bufferEnd, FmtSpec spec);
