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

int vsnprintf(char *a, u32 b, const char *c, u8 *d);
int printf(u8 *a, ...);
s32 FormatPutBuffer(void *a, u8 *b, s32 c);
s32 FormatPutFwrite(void *a, u8 *b, s32 c);

#ifdef __cplusplus
}
#endif
