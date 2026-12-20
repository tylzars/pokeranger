#pragma once

#include "types.h"
#include "print_memory_multibyte_write.h"
#include "sound_archive_load.h"

typedef struct Unk020f9f98 {
    /* 00 */ OSMutex mUnk_00;
    /* 14 */ u8 pad_14[4];
} Unk020f9f98;

typedef struct Unk020f12f8B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 (*mUnk_04)(u8 *a, u16 b);
} Unk020f12f8B;

typedef struct Unk020f12f8 {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ Unk020f12f8B *mUnk_08;
} Unk020f12f8;

#ifdef __cplusplus
extern "C" {
#endif

void func_020d2df0(u8 *a, u32 *b);
u32 func_020d2df4(const u8 *a, u32 b, u32 c, FILE *d);
u32 func_020d30c0(const u8 *a, u32 b, u32 c, FILE *d);
s32 func_020d31f0(FILE *a);
u32 func_020d32d8(u8 *a, const u16 *b, u32 c);
u32 func_020d3364(u8 *a, u16 b);

#ifdef __cplusplus
}
#endif
