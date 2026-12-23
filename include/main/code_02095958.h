#pragma once

#include "types.h"

struct Unk02014c24;

struct Unk02092d04K {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
};

typedef struct Unk02095a88 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ Unk02092d04K mUnk_04;
} Unk02095a88;

Unk02092d04K *func_02095a88(Unk02095a88 *record, s32 mapId, s32 index);

struct Unk02095958A {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[2];
};

struct CopiedMapObjectRecord {
    /* 00 */ s32 mYakumonoStatus;
    /* 04 */ s32 mYakumonoId;
    /* 08 */ s16 mMapId;
    /* 0a */ s16 mIndex;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[2];
};

void func_02095958(Unk02095958A *records, Unk02014c24 *copy);
void ResetMapObjectRecords(Unk02095958A *record);
void func_020959c8(Unk02095958A *records, Unk02014c24 *copy);
void func_02095a20(Unk02095a88 *record, Unk02092d04K *data);
Unk02092d04K *func_02095a44(Unk02095a88 *record, s32 mapId, s32 index);

void NopMapObjectRecord(void *mem);
u8 *func_02095ab8(u8 *table);
u8 *func_02095ad8(u8 *table);
void InitMapObjectRecord(void *mem);
