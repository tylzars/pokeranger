#pragma once

#include "types.h"
#include "string_length_count.h"

typedef struct FormatPutTarget {
    /* 00 */ char *mBuffer;
    /* 04 */ u32 mSize;
    /* 08 */ u32 mWrittenCount;
} FormatPutTarget;

#ifdef __cplusplus
extern "C" {
#endif

int sprintf(char *buf, const char *fmt, ...);
int vsnprintf(char *buffer, size_t size, const char *format, u8 *args);
int printf(const char *format, ...);
s32 FormatPutBuffer(void *target, const char *source, s32 count);
s32 FormatPutFwrite(void *file, const char *source, s32 count);

#ifdef __cplusplus
}
#endif
