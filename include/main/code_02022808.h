#pragma once

#include "types.h"
#include "main/code_0206fa70.h"
#include "main/code_020b62ac.h"
#include "main/code_02026ff0.h"
#include "main/code_02028004.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_02053f40.h"
#include "main/code_02002970.h"
#include "main/code_0206facc.h"
#include "main/code_0206fd84.h"
#include "main/code_02027124.h"
#include "main/code_020b20e8.h"
#include "main/code_020b132c.h"

struct Unk02024a4c;

struct Unk02022808D {
    /* 0x0 */ s32 mUnk_00;
    /* 0x4 */ s32 mUnk_04;
    /* 0x8 */ s32 mUnk_08;
    /* 0xc */ s32 mUnk_0c;
};

struct Unk02022808B {
    union {
        struct {
            /* 0x00 */ u16 mUnk_00;
            /* 0x02 */ u16 mUnk_02;
        };
        struct {
            /* 0x00 */ s16 mUnk_00_s;
            /* 0x02 */ s16 mUnk_02_s;
        };
    };
    /* 0x04 */ Unk02022808D mUnk_04;
    /* 0x14 */ s32 mUnk_14;
};

struct Unk02022808C {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s16 mUnk_10;
    /* 0x12 */ u8 pad_12[2];
};

struct Unk02022808F {
    virtual s32 vfunc_00();
    virtual void vfunc_04();
};

struct Unk02022808G {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(s32 a);
};

struct Unk02022808P : Unk0206a318C {
    Unk02022808P() {
        mUnk_00 = 0;
        mUnk_04 = 0;
    }
};

struct Unk02022808H {
    Unk02022808H() {
        mUnk_18.mUnk_00 = 0;
        mUnk_20.mUnk_00 = 0;
        mUnk_20.mUnk_04 = 0;
    }
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ Unk02003260G mUnk_18;
    /* 0x20 */ Unk0206a318C mUnk_20;
};

struct Unk02022808I {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s16 mUnk_04;
    /* 0x06 */ s16 mUnk_06;
    /* 0x08 */ s16 mUnk_08;
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ s16 mUnk_0e;
    /* 0x10 */ s16 mUnk_10;
    /* 0x12 */ u8 pad_12[2];
};

struct Unk02022808K {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ s16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ s16 mUnk_08;
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ s16 mUnk_0e;
};

struct Unk02022808J {
    Unk02022808J() {
        mUnk_04.mUnk_00 = 0;
        mUnk_04.mUnk_04 = 0;
    }
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ Unk0206a318C mUnk_04;
};

struct Unk02022808L {
    Unk02022808L() {
        mUnk_08.x = mUnk_08.y = mUnk_08.z = 0;
        mUnk_14.mUnk_00 = 0;
        mUnk_14.mUnk_04 = 0;
    }
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ Vec3 mUnk_08;
    /* 0x14 */ Unk0206a318C mUnk_14;
};

// the member at 0x55cc (vtable data_020e639c)
class Anchor : public EffectBase {
public:
    Anchor();
    virtual ~Anchor() {}

    /* 0x2b8 */ Unk02007048B *mUnk_2b8;
};

// the member at 0x5888 (vtable data_020e636c)
class LineFlash : public EffectBase {
public:
    LineFlash();
    virtual ~LineFlash() {}

    /* 0x2b8 */ Unk02007048B *mUnk_2b8;
    /* 0x2bc */ Unk02007048B *mUnk_2bc;
};

struct Unk02022808O : Vec3 {
    Unk02022808O(s32 a, s32 b, s32 c) {
        func_020b1468(this, a, b, c);
    }
};

struct CaptureLine {
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    CaptureLine();
    ~CaptureLine();
    virtual void func_02021cc0();
    virtual void func_02021c70();

    /* 0x0004 */ HSN::CameraStd mUnk_0004;
    /* 0x0048 */ void *mUnk_48;
    /* 0x004c */ u32 mUnk_004c[18];
    /* 0x0094 */ Unk020b63a0C mUnk_0094[19];
    /* 0x0178 */ MapFgmHandle mUnk_0178[4];
    /* 0x01f8 */ UnkStruct_0206facc mUnk_01f8;
    /* 0x0400 */ Unk02022808B mUnk_0400[128];
    /* 0x1000 */ s32 mUnk_1000;
    /* 0x1004 */ s32 mUnk_1004;
    /* 0x1008 */ s32 mUnk_1008;
    /* 0x100c */ s32 mUnk_100c;
    /* 0x1010 */ s32 mUnk_1010;
    /* 0x1014 */ Unk02022808B mUnk_1014[5][128];
    /* 0x4c14 */ Unk02022808C mUnk_4c14[5];
    /* 0x4c78 */ s32 mUnk_4c78;
    /* 0x4c7c */ s32 mUnk_4c7c;
    /* 0x4c80 */ u8 mUnk_4c80;
    /* 0x4c81 */ u8 mUnk_4c81;
    /* 0x4c82 */ u8 mUnk_4c82;
    /* 0x4c83 */ u8 mUnk_4c83;
    /* 0x4c84 */ s16 mUnk_4c84;
    /* 0x4c86 */ s16 mUnk_4c86;
    /* 0x4c88 */ s32 mUnk_4c88;
    /* 0x4c8c */ s32 mUnk_4c8c;
    /* 0x4c90 */ s32 mUnk_4c90;
    /* 0x4c94 */ s32 mUnk_4c94;
    /* 0x4c98 */ s32 mUnk_4c98;
    /* 0x4c9c */ s32 mUnk_4c9c;
    /* 0x4ca0 */ Unk02022808O mUnk_4ca0;
    /* 0x4cac */ Unk02022808O mUnk_4cac;
    /* 0x4cb8 */ Unk02026ff0B mUnk_4cb8[10];
    /* 0x4d30 */ Unk02026ff0B mUnk_4d30[10];
    /* 0x4da8 */ u8 mUnk_4da8;
    /* 0x4da9 */ u8 pad_4da9[3];
    /* 0x4dac */ s32 mUnk_4dac;
    /* 0x4db0 */ s32 mUnk_4db0;
    /* 0x4db4 */ s64 mUnk_4db4;
    /* 0x4dbc */ s32 mUnk_4dbc;
    /* 0x4dc0 */ Unk02022808K mUnk_4dc0[128];
    /* 0x55c0 */ Unk02022808O mUnk_55c0;
    /* 0x55cc */ Anchor mUnk_55cc;
    /* 0x5888 */ LineFlash mUnk_5888;
    /* 0x5b48 */ Unk02028004 mUnk_5b48;
    /* 0xdd48 */ s32 mUnk_dd48;
    /* 0xdd4c */ s32 mUnk_dd4c;
    /* 0xdd50 */ Unk02022808O mUnk_dd50;
    /* 0xdd5c */ s32 mUnk_dd5c;
    /* 0xdd60 */ Unk02022808L mUnk_dd60[4];
    /* 0xddd0 */ Unk02022808P mUnk_ddd0;
    /* 0xddd8 */ Unk02022808H mUnk_ddd8[4];
    /* 0xde78 */ Unk02022808I mUnk_de78[10];
    /* 0xdf40 */ Unk02022808J mUnk_df40[8];
    /* 0xdfa0 */ Unk02022808J mUnk_dfa0[10];
    /* 0xe018 */ Unk02022808J mUnk_e018[8];
    /* 0xe078 */ Unk02022808J mUnk_e078[10];
    /* 0xe0f0 */ Unk02022808J mUnk_e0f0[6];
    /* 0xe138 */ Unk02022808P mUnk_e138[6];
    /* 0xe168 */ Unk02022808P mUnk_e168[6];
    /* 0xe198 */ Unk02022808P mUnk_e198[6];
    /* 0xe1c8 */ s32 mUnk_e1c8;
    /* 0xe1cc */ s32 mUnk_e1cc;
    /* 0xe1d0 */ s32 mUnk_e1d0;
    /* 0xe1d4 */ Vec3 mUnk_e1d4;
    /* 0xe1e0 */ Vec3 mUnk_e1e0;
    /* 0xe1ec */ Vec3 mUnk_e1ec;
    /* 0xe1f8 */ s32 mUnk_e1f8;
    /* 0xe1fc */ s32 mUnk_e1fc;
    /* 0xe200 */ u32 mUnk_e200;
    /* 0xe204 */ s32 mUnk_e204;
    /* 0xe208 */ Unk02022808D mUnk_e208[10];
    /* 0xe2a8 */ s32 mUnk_e2a8;
    /* 0xe2ac */ u8 mUnk_e2ac;
    /* 0xe2ad */ u8 pad_e2ad[3];
    /* 0xe2b0 */ s32 mUnk_e2b0;
    /* 0xe2b4 */ s32 mUnk_e2b4;
    /* 0xe2b8 */ s32 mUnk_e2b8;
    /* 0xe2bc */ s32 mUnk_e2bc;
    /* 0xe2c0 */ s32 mUnk_e2c0;
    /* 0xe2c4 */ u8 pad_e2c4[0xec];
    /* 0xe3b0 */ s32 mUnk_e3b0;
    /* 0xe3b4 */ s32 mUnk_e3b4;
    /* 0xe3b8 */ s32 mUnk_e3b8;
    /* 0xe3bc */ s32 mUnk_e3bc;
    /* 0xe3c0 */ s32 mUnk_e3c0;
    /* 0xe3c4 */ s32 mUnk_e3c4;
    /* 0xe3c8 */ s32 mUnk_e3c8;
    /* 0xe3cc */ s32 mUnk_e3cc;
};

// Declared here until the code that defines them is added.
extern "C" {}

void func_02022808(CaptureLine *a);
