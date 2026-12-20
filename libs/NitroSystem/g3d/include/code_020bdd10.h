#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

void func_020bdd10(void *mem, u32 size, void *data1, u32 data2);

#ifdef __cplusplus
}
#endif
typedef struct Unk020f5a6cC {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ u32 mUnk_0c;
} Unk020f5a6cC;

typedef struct Unk020f5a6cB {
    /* 00 */ u8 pad_00[8];
    /* 08 */ u32 mUnk_08;
    /* 0c */ Unk020f5a6cC mUnk_0c[1];
} Unk020f5a6cB;

typedef struct Unk020f5a6cD {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24;
} Unk020f5a6cD;

typedef FSFileID Unk020f5a6cF;

typedef struct Unk020f5a6c {
    /* 00 */ NNSSndArcHeader mUnk_00;
    /* 30 */ u32 mUnk_30;
    /* 34 */ u8 mUnk_34[0x44];
    /* 78 */ Unk020f5a6cF mUnk_78;
    /* 80 */ Unk020f5a6cB *mUnk_80;
    /* 84 */ void *mUnk_84;
    /* 88 */ Unk020f5a6cD *mUnk_88;
} Unk020f5a6c;
