#pragma once

#include "types.h"
#include "thread_scheduler_2.h"
#include "code_020c6f30.h"
#include "linked_list_ops.h"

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

typedef struct Unk020f5a6cE {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04[1];
} Unk020f5a6cE;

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

typedef struct Unk020f68d0 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[6];
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
} Unk020f68d0;

typedef void (*Unk020f699cB)(OSThread *a, OSThread *b);

typedef struct Unk020f699c {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    union {
        /* 04 */ u16 mUnk_04;
        /* 04 */ OSThread *mUnk_04B;
    };
    /* 08 */ OSThread *mUnk_08;
    /* 0c */ OSThread *mUnk_0c;
    /* 10 */ Unk020f699cB mUnk_10;
    /* 14 */ OSThread *mUnk_14[16];
} Unk020f699c;

extern Unk020f5a6c *sCurrent;
extern Unk020f68d0 gVramBankMasks;
extern Unk020f699c data_020f699c;
extern Unk020f699cB data_020f698c;

typedef struct Unk020f6994 {
    /* 00 */ OSThread *mUnk_00;
} Unk020f6994;
extern Unk020f6994 *data_020f6994;

extern s32 sTexPltt;
extern u32 gTexturePaletteLoadBankMask;

struct Unk020f5ab0 {
    /* 000 */ OSThread mUnk_00;
    /* 094 */ u8 pad_94[0x494 - 0x94];
    /* 494 */ u16 mUnk_494;
    /* 496 */ u8 pad_496[2];
    /* 498 */ OSMutex mUnk_498;
    /* 4ac */ NNSFndList mUnk_4ac;
};
typedef struct Unk020f5ab0 Unk020f5ab0;
extern Unk020f5ab0 *data_020f5ab0;
extern s32 sChannelLock;

typedef struct Unk020f9f50 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x8];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10[0xc];
    /* 1c */ s32 mUnk_1c;
} Unk020f9f50;
extern Unk020f9f50 data_020f9f50;
extern s32 data_020f9e4c;
