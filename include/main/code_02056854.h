#pragma once

#include "types.h"

struct Unk02056854A {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
};

struct Unk02096248F;

struct MapRecord {
    /* 00 */ char *mName;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s8 mUnk_08;
    /* 09 */ s8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 pad_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 pad_11[0x3];
    /* 14 */ Unk02096248F *mUnk_14;
};

s32 LookupMapRecordIndex(Unk02056854A *object);
MapRecord *GetMapRecord(void *object, s32 index);
s32 FindMapRecordIndex(void *object, const char *name);
