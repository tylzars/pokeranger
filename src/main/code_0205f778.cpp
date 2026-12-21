#include "main/code_0205f778.h"
#include "main/code_020519cc.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_02053dd0.h"
#include "main/code_02053e88.h"
#include "main/code_020b20b0.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b6480.h"
#include "main/code_020b6494.h"
#include "main/code_02007558.h"
#include "code_020c3de4.h"
#include "registers.h"
#include "main/code_0205ff3c.h"
#include "main/code_0204efa8.h"
#include "main/code_020346f0.h"

#pragma thumb on

void func_0205f778(Unk0205f738 *a, s32 b, s32 c) {
    if (c == -1) {
        c = 0x78;
    }
    if (b != 0) {
        a->mUnk_42 = 1;
        func_020616b0(&a->mUnk_7c, c);
    } else {
        a->mUnk_42 = 0;
        func_02061694(&a->mUnk_7c, c);
    }
}

void func_0205f7b0(Unk0205f738 *a, s32 b) {
    a->mUnk_e0.mUnk_28 = b;
}

void func_0205f7bc(Unk0205f738 *a, s32 b) {
    a->mUnk_44 = b;
    if (b != 0) {
        a->mUnk_e0.mUnk_1d = 1;
    } else {
        a->mUnk_e0.mUnk_1d = 0;
    }
}

void func_0205f7d8(Unk0205f738 *a, s32 b) {
    a->mUnk_a8.mUnk_28 = b;
}

void func_0205f7e0(Unk0205f738 *a, s32 b) {
    a->mUnk_43 = b;
    if (b != 0) {
        a->mUnk_a8.mUnk_1d = 1;
    } else {
        a->mUnk_a8.mUnk_1d = 0;
    }
}

void func_0205f7fc(Unk0205f738 *a, s32 b, s32 c) {
    a->mUnk_50.mUnk_18 = b;
    a->mUnk_50.mUnk_1c = c;
}

void func_0205f804(Unk0205f738 *a, s32 b) {
    a->mUnk_50.mUnk_14 = b;
}

Unk020519ccC::~Unk020519ccC() {
    s32 i;

    for (i = 0; i < mUnk_0000; i++) {
        func_020b20b0(mUnk_0004[i].mUnk_04);
    }
    mUnk_0000 = 0;
    func_0205fee8(&mUnk_0408);
    func_0205fbb4(&mUnk_03e4);
    func_02060290(&mUnk_03c4);
    ((UnkStruct_02060c48 *) &mUnk_0364)->UnkStruct_02060c48::~UnkStruct_02060c48();
    ((UnkStruct_02060c48 *) &mUnk_0304)->UnkStruct_02060c48::~UnkStruct_02060c48();
    ((UnkStruct_02060c48 *) &mUnk_02a4)->UnkStruct_02060c48::~UnkStruct_02060c48();
    ((UnkStruct_02060c48 *) &mUnk_0244)->UnkStruct_02060c48::~UnkStruct_02060c48();
    func_020605a8(&mUnk_0208);
    func_02060a7c(&mUnk_014c);
    func_0206136c(&mUnk_0118);
    func_02061b74(&mUnk_00e0);
    func_02061b88(&mUnk_00a8);
    func_020616d4(&mUnk_007c);
    func_02061ef0(&mUnk_0050);
}

Unk020519ccC::Unk020519ccC(UnkStruct_020519cc *a) {
    mUnk_0040 = 0;
    mUnk_0041 = 0;
    mUnk_0042 = 0;
    mUnk_0043 = 0;
    mUnk_0044 = 0;
    mUnk_0045 = 0;
    mUnk_0046 = 0;
    mUnk_0047 = 0;
    mUnk_004c = a;
    func_02061f08(&mUnk_0050, a);
    func_020616e4(&mUnk_007c, a);
    func_02061b9c(&mUnk_00a8, a, 0x7fff, -1, -1);
    func_02061700(&mUnk_00e0, a);
    func_0206137c(&mUnk_0118, a);
    func_02060a94(&mUnk_014c, a);
    func_020605b8(&mUnk_0208, a);
    func_02060c48(&mUnk_0244, a, 0x7fff);
    func_02060c48(&mUnk_02a4, a, 0x14a5);
    func_02060c48(&mUnk_0304, a, 0x7c1f);
    func_02060c48(&mUnk_0364, a, 0x5294);
    func_020602a0(&mUnk_03c4, a);
    func_0205fbc4(&mUnk_03e4, a);
    func_0205fef8(&mUnk_0408, a);
    mUnk_0000 = 0;
}

void func_0205f9e0(Unk0205f778C *a) {
    a->mUnk_19 = 0;
}

void func_0205f9e8(Unk0205f778C *a) {
    u32 t1;
    u32 t2;
    s32 x;
    s32 y;
    u32 p;
    u32 q;
    u32 r;
    u32 u;

    if (a->mUnk_19 != 0) {
        if (a->mUnk_18 == 0) {
            func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, data_020e7c6c, 6);
            a->mUnk_18 = 1;
        }
        reg_G3_VIEWPORT = 0xbfff0000;
        reg_G3_COLOR = 0x7fff;
        reg_G3_MTX_MODE = 0;
        G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
        reg_G3_MTX_STORE = 0;
        reg_G3_MTX_PUSH = 0;
        reg_G3_MTX_MODE = 2;
        reg_G3_MTX_IDENTITY = 0;
        t1 = func_020b63b8(&a->mUnk_04);
        t2 = func_020b63a0(&a->mUnk_04);
        reg_G3_POLYGON_ATTR = 0x011e00c0;
        reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x59230000;
        reg_G3_TEXPLTT_BASE = t2 >> 4;
        reg_G3_BEGIN_VTXS = 1;
        x = a->mUnk_1a;
        y = a->mUnk_1c;
        q = (u16) (y << 20 >> 16) << 16;
        p = (u16) (x << 20 >> 16);
        reg_G3_TEXCOORD = p | q;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        r = (u16) ((x + 0x100) << 20 >> 16);
        reg_G3_TEXCOORD = r | q;
        reg_G3_VTX_XY = 0x10001000;
        u = (u16) ((y + 0x100) << 20 >> 16) << 16;
        reg_G3_TEXCOORD = r | u;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_TEXCOORD = p | u;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
}

void func_0205fb54(Unk0205f778C *a) {
    if (a->mUnk_19 != 0) {
        if (a->mUnk_1e != 0) {
            a->mUnk_1e--;
            return;
        }
        a->mUnk_1e = func_020b2bd4((Unk020b2bfc *) &a->mUnk_10, 4) + 1;
        a->mUnk_1a = func_020b2bd4((Unk020b2bfc *) &a->mUnk_10, 16);
        a->mUnk_1c = func_020b2bd4((Unk020b2bfc *) &a->mUnk_10, 16);
    }
}

void func_0205fb94(Unk0205f778C *a) {
    if (a->mUnk_19 != 0) {
        if (a->mUnk_20 != 0) {
            a->mUnk_20--;
        } else {
            func_0205f9e0(a);
        }
    }
}

Unk0205f778C *func_0205fbb4(Unk0205f778C *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f778C *func_0205fbc4(Unk0205f778C *a, UnkStruct_020519cc *b) {
    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    a->mUnk_10 = 7;
    a->mUnk_14 = 7;
    a->mUnk_19 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1a = 0;
    a->mUnk_1c = 0;
    a->mUnk_1e = 0;
    return a;
}

void func_0205fbe8(Unk0205f778D *a) {
    a->mUnk_18 = 0x708;
}

void func_0205fbf4(Unk0205f778D *a) {
    a->mUnk_10 = 0;
}

void func_0205fbfc(Unk0205f778D *a) {
    a->mUnk_10 = 1;
}

// non-matching: size, frame: the two struct copies at +0x36 and +0x4a use sp+92 / sp+68 and sp+104 / sp+80 vs sp+88 /
// sp+64 and sp+100 / sp+76; the word at +0xec held in r0 and stored to sp+60 vs held in r4 and stored to sp+56; the
// shifted sum at +0xdc in r4 vs r7; the or results stored after +0xf2 reach sp+64 vs sp+60; 4 bytes smaller (0x28c vs
// 0x290); 96 words differ (first +0xc)
void func_0205fc04(Unk0205f778D *a) {
    u8 *g;
    u32 t1;
    u32 t2;
    s32 k;
    s32 x;
    s32 z;
    u32 c;
    u32 c16;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    u32 v6;

    if (a->mUnk_10 == 0) {
        return;
    }
    if (a->mUnk_11 == 0) {
        func_02061f70(&a->mUnk_00->mUnk_0374, &a->mUnk_04, data_020e7c7c, 6);
        a->mUnk_11 = 1;
    }
    g = data_020f44bc->mUnk_6f18;
    if (g == 0) {
        return;
    }
    Vec3 v = func_02053e88(g);
    Vec3 w = func_02053dd0(g, (Unk02003260C *) a->mUnk_00);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_COLOR = 0;
    reg_G3_MTX_MODE = 0;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0x1000, -0x1000, 0x1000, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_IDENTITY = 0;
    t1 = func_020b63b8(&a->mUnk_04);
    t2 = func_020b63a0(&a->mUnk_04);
    reg_G3_POLYGON_ATTR = 0x011e00c0;
    reg_G3_TEXIMAGE_PARAM = (t1 >> 3) | 0x5a400000;
    reg_G3_TEXPLTT_BASE = t2 >> 4;
    k = a->mUnk_14 + 0x80000;
    x = -((w.x - v.x) >> 9) << 5;
    z = ((w.z - v.z) >> 9) << 5;
    reg_G3_BEGIN_VTXS = 1;
    c = (u16) (-k << 8 >> 16);
    c16 = c << 16;
    reg_G3_TEXCOORD = c | c16;
    v1 = (u16) (s16) (z + 0x2000) << 16;
    v2 = (u16) (s16) (x - 0x2000);
    reg_G3_VTX_16 = v2 | v1;
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = c16 | 0x800;
    v3 = (u16) (s16) x;
    reg_G3_VTX_XY = v3 | v1;
    reg_G3_TEXCOORD = 0x08000800;
    v4 = (u16) (s16) z << 16;
    reg_G3_VTX_XY = v3 | v4;
    reg_G3_TEXCOORD = c | 0x08000000;
    reg_G3_VTX_XY = v2 | v4;
    reg_G3_TEXCOORD = c16;
    reg_G3_VTX_16 = v3 | v1;
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = c | c16;
    v5 = (u16) (s16) (x + 0x2000);
    reg_G3_VTX_XY = v5 | v1;
    reg_G3_TEXCOORD = c;
    reg_G3_VTX_XY = v5 | v4;
    reg_G3_TEXCOORD = 0x08000800;
    reg_G3_VTX_XY = v3 | v4;
    reg_G3_TEXCOORD = c;
    reg_G3_VTX_16 = v2 | v4;
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = 0x08000800;
    reg_G3_VTX_XY = v3 | v4;
    reg_G3_TEXCOORD = c16;
    v6 = (u16) (s16) (z - 0x2000) << 16;
    reg_G3_VTX_XY = v3 | v6;
    reg_G3_TEXCOORD = c | c16;
    reg_G3_VTX_XY = v2 | v6;
    reg_G3_TEXCOORD = 0x08000800;
    reg_G3_VTX_16 = v3 | v4;
    reg_G3_VTX_16 = 0;
    reg_G3_TEXCOORD = c;
    reg_G3_VTX_XY = v5 | v4;
    reg_G3_TEXCOORD = c16;
    reg_G3_VTX_XY = v5 | v6;
    reg_G3_END_VTXS = 0;
}

void func_0205fe94(Unk0205f778D *a) {
    s32 t;
    s32 d;

    if (a->mUnk_10 != 0) {
        if (a->mUnk_18 > 0) {
            t = -0x100000;
        } else {
            t = 0x40000;
        }
        d = t - a->mUnk_14;
        if (d > 0x4000) {
            a->mUnk_14 = a->mUnk_14 + 0x4000;
            return;
        }
        if (d < 0x4000) {
            a->mUnk_14 = a->mUnk_14 - 0x4000;
            return;
        }
        a->mUnk_14 = t;
    }
}

void func_0205fed4(Unk0205f778D *a) {
    if (a->mUnk_10 != 0) {
        if (a->mUnk_18 > 0) {
            a->mUnk_18 = a->mUnk_18 - 1;
        }
    }
}

Unk0205f778D *func_0205fee8(Unk0205f778D *a) {
    func_020b6480((Unk02007558 *) &a->mUnk_04);
    return a;
}

Unk0205f778D *func_0205fef8(Unk0205f778D *a, UnkStruct_020519cc *b) {
    a->mUnk_00 = b;
    func_020b6494((Unk020b6494 *) &a->mUnk_04);
    a->mUnk_10 = 0;
    a->mUnk_11 = 0;
    a->mUnk_14 = 0x40000;
    a->mUnk_18 = 0;
    return a;
}

s32 func_0205ff18(Unk0205f778B *a) {
    if (a->mUnk_1c != 0) {
        if (a->mUnk_12 >= 30 && a->mUnk_12 <= 50) {
            return 1;
        }
    }
    return 0;
}

void func_0205ff30(Unk0205f778B *a) {
    a->mUnk_1c = 1;
    a->mUnk_12 = 0;
}
