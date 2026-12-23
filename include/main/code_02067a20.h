#pragma once

#include "types.h"
#include "main/code_02066e28.h"
#include "main/code_02067cf4.h"
#include "main/code_02007558.h"
#include "main/code_020b62ac.h"

struct Unk02067a20 {
    Unk02067a20();
    ~Unk02067a20();

    /* 00 */ void *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u8 mUnk_10[0xc];
    /* 1c */ s8 mUnk_1c;
    /* 1d */ u8 pad_1d[3];
};

typedef struct Unk020f46b0 Unk020f46b0;
extern Unk020f46b0 *data_020f46b0;

struct Unk020f46b0 {
    Unk020f46b0();
    ~Unk020f46b0();

    /* 0000 */ PolygonEffect mUnk_0000[12];
    /* 0f00 */ Unk02067a20 mUnk_0f00[3];
    /* 0f60 */ void *mUnk_0f60;
    /* 0f64 */ void *mUnk_0f64;
    /* 0f68 */ u32 mUnk_0f68;
    /* 0f6c */ u32 mUnk_0f6c;
    /* 0f70 */ u8 mUnk_0f70[0x18];
};

void func_02067c20(PolygonEffectRef *a, Vec3 *b);
BOOL func_02067c70(PolygonEffectRef *a);
