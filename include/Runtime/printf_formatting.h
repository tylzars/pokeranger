#pragma once

#include "types.h"
#include "print_format_specifier_parsing.h"
#include "double_to_decimal_digits.h"

s32 FormatToWriter(s32 (*writer)(void *, const char *, s32), void *writerArg, const char *format, u8 *args);

void RoundDecimal(DecimalDigits *number, s32 keep);

char *FormatInteger(s32 value, char *bufferEnd, FmtSpec spec);
char *FormatLongLong(s64 value, char *bufferEnd, FmtSpec spec);

char *FormatHexDouble(double value, char *bufferEnd, FmtSpec spec);

char *FormatDouble(double value, char *bufferEnd, FmtSpec spec);
