#pragma once

#include "types.h"

s32 FormatToWriter(s32 (*writer)(void *, u8 *, s32), void *writerArg, u8 *format, u8 *args);
