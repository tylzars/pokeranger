#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Unk020d3544 {
    char *mUnk_00;
    u32 mUnk_04;
    u32 mUnk_08;
} Unk020d3544;

int vsnprintf(char *a, u32 b, const char *c, u8 *d);
int printf(u8 *a, ...);
s32 FormatPutBuffer(void *a, u8 *b, s32 c);
s32 FormatPutFwrite(void *a, u8 *b, s32 c);

#ifdef __cplusplus
}
#endif
