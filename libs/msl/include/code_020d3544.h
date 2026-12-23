#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FormatPutTarget {
    /* 00 */ char *mBuffer;
    /* 04 */ u32 mSize;
    /* 08 */ u32 mWrittenCount;
} FormatPutTarget;

int vsnprintf(char *buffer, u32 size, const char *format, u8 *args);
int printf(u8 *format, ...);
s32 FormatPutBuffer(void *target, u8 *source, s32 count);
s32 FormatPutFwrite(void *file, u8 *source, s32 count);

#ifdef __cplusplus
}
#endif
