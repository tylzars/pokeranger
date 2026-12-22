#pragma once

#include "types.h"
#include "main/code_02007354.h"
#include "main/code_02003260G.h"
#include "main/code_0206a318.h"

struct PolygonEffect : public ZSort {
    PolygonEffect();
    virtual ~PolygonEffect();
    virtual Vec3 *vfunc_08();

    /* 030 */ s32 mUnk_30;
    /* 034 */ u8 mUnk_34;
    /* 035 */ u8 mUnk_35;
    /* 036 */ u8 mUnk_36;
    /* 037 */ u8 pad_037;
    /* 038 */ u16 mUnk_38;
    /* 03a */ u8 pad_03a[2];
    /* 03c */ u32 mUnk_3c;
    /* 040 */ s32 mUnk_40;
    /* 044 */ s32 mUnk_44;
    union {
        /* 048 */ s32 mUnk_48;
        /* 048 */ u16 mUnk_48_h[2];
    };
    /* 04c */ s32 mUnk_4c;
    /* 050 */ Vec3 mUnk_50;
    /* 05c */ Vec3 mUnk_5c;
    /* 068 */ Vec3 mUnk_68;
    /* 074 */ Vec3 mUnk_74;
    /* 080 */ Vec3 mUnk_80;
    /* 08c */ Vec3 mUnk_8c;
    /* 098 */ u8 pad_098[0x18];
    /* 0b0 */ u8 mUnk_b0;
    /* 0b1 */ u8 pad_0b1[3];
    /* 0b4 */ s32 mUnk_b4[4];
    /* 0c4 */ u8 pad_0c4[0x6c];
    /* 130 */ Unk0206a318C mUnk_130;
    /* 138 */ Unk02003260G mUnk_138;
};

PolygonEffect *func_02066ea4(PolygonEffect *p, s32 q);
