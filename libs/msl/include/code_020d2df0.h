#pragma once

#include "types.h"
#include "print_memory_multibyte_write.h"
#include "sound_archive_load.h"

typedef struct Unk020f9f98 {
    /* 00 */ OSMutex mUnk_00;
    /* 14 */ u8 pad_14[4];
} Unk020f9f98;

typedef struct Unk020f1330 {
    /* 00 */ char *mUnk_00;
    /* 04 */ char *mUnk_04;
    /* 08 */ char *mUnk_08;
    /* 0c */ char *mUnk_0c;
    /* 10 */ char *mUnk_10;
    /* 14 */ char *mUnk_14;
    /* 18 */ char *mUnk_18;
    /* 1c */ char *mUnk_1c;
} Unk020f1330;

typedef struct Unk020f1320 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ u16 *mUnk_0c;
} Unk020f1320;

typedef struct Unk020f12e4 {
    /* 00 */ s32 (*mUnk_00)(u16 *a, const u8 *b, u32 c);
    /* 04 */ int (*mUnk_04)(char *dst, u16 wc);
} Unk020f12e4;

typedef struct Unk020f12f8 {
    /* 00 */ Unk020f1330 *mUnk_00;
    /* 04 */ Unk020f1320 *mUnk_04;
    /* 08 */ Unk020f12e4 *mUnk_08;
} Unk020f12f8;

extern Unk020f9f98 data_020f9f98[];
extern FILE data_020f11f0[];
extern FILE data_020f123c;
extern FILE data_020f1288;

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
