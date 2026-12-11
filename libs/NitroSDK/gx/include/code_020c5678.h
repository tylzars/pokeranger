#pragma once

#include "types.h"

typedef struct Unk020c5678 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
} Unk020c5678;

#ifdef __cplusplus
extern "C" {
#endif

void GX_EndLoadTex(void);
void GX_LoadTex(const void *src, u32 offset, u32 size);
void GX_BeginLoadTex(void);

#ifdef __cplusplus
}
#endif
