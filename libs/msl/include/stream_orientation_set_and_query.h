#pragma once

#include "stream_write_and_wide_string_conversion.h"

// mWideMode values: not set yet, set by a negative fwide mode, set by a positive fwide mode.
typedef enum FileWideMode {
    FILE_WIDE_MODE_UNSET = 0,
    FILE_WIDE_MODE_NEGATIVE = 1,
    FILE_WIDE_MODE_POSITIVE = 2,
} FileWideMode;

#define FILE_KIND_NONE 0

#ifdef __cplusplus
extern "C" {
#endif

int fwide(FILE *stream, int mode);

#ifdef __cplusplus
}
#endif
