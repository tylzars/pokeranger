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

int func_020d3544(char *a, u32 b, const char *c, u8 *d);
int func_020d35ac(u8 *a, ...);
s32 func_020d36c0(void *a, u8 *b, s32 c);
s32 func_020d370c(void *a, u8 *b, s32 c);

#ifdef __cplusplus
}
#endif
