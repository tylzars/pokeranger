#include "ov013/code_02104588.h"
#include "main/code_0201f034.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201dba4.h"
#include "main/code_020b5504.h"
#include "main/code_020b494c.h"
#include "main/code_02006e80.h"
#include "code_020cc1b8.h"
#include "main/code_02097f74.h"
#include "main/code_020b6714.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02064824.h"
#include "main/code_020519cc.h"
#include "main/code_020021e8.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b6494.h"
#include "main/code_020b6480.h"
#include "main/code_02001af4.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020b132c.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_0202a088.h"
#include "main/code_02074ad4.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "registers.h"
#include "main/code_0201f150.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_0201cf54.h"
#include "main/code_0204efa8.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_020b567c.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "ov013/code_02106ed4.h"
#include "ov013/code_02104df8.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"
#include "ov013/code_020faff0.h"

static inline Unk020519ccH *func_ov013_02104588_inline(void *p) {
    return new (p) Unk020519ccH(0x2e, 14, 0x19000, 0);
}

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Unk02007048::~Unk02007048() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

s32 UnkStruct_021048b0::func_ov013_02104b70(u16 *a, s32 b, s32 c) {
    UnkStruct_020f1878 *s;
    s32 x;
    s32 y;
    s32 i;
    mUnk_10->func_ov013_021049ec(b);
    mUnk_2b = 0;
    mUnk_2c = 0;
    i = mUnk_29;
    if (i == mUnk_28 - 1 && a[i] != 0) {
        func_ov013_02104890(mUnk_18, 12, 128 - c, 82);
    } else {
        func_ov013_02104890(mUnk_18, i, 128 - c, 82);
    }
    i = mUnk_29;
    if (i < 4) {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 57 - c, 66);
    } else if (i < 8) {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 66 - c, 66);
    } else {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 75 - c, 66);
    }
    func_ov013_02104890(mUnk_1c, 15, 136 - c, 81);
    if (mUnk_2a == 0) {
        return 0;
    }
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        s = data_020f1878;
        x = (u32) (s->mUnk_1c.mUnk_02 - 12) / 13;
        y = (u32) (s->mUnk_1c.mUnk_04 - 47) / 15;
        if (x >= 0 && x < 18 && y >= 0 && y < 5) {
            if (x >= 14 && x <= 17) {
                if (y == 4) {
                    mUnk_10->func_ov013_02104918(9, 195, 158 - (y + 1) * 15, 0x400, 15);
                    i = mUnk_29;
                    if (i != 0) {
                        s32 k = i;
                        while (k >= 0) {
                            if (a[k] != 0 && a[k] != 32) {
                                break;
                            }
                            k--;
                        }
                        if (k < 0) {
                            for (; i >= 0; i--) {
                                a[i] = 0;
                            }
                            mUnk_29 = 0;
                            mUnk_2b = 1;
                        }
                    } else {
                        mUnk_2b = 1;
                    }
                    mUnk_00.func_v2(34);
                    return 1;
                } else if (y == 3) {
                    mUnk_10->func_ov013_02104918(9, 195, 158 - (y + 1) * 15, 0x400, 15);
                    mUnk_2b = 1;
                    i = mUnk_29;
                    if (i == mUnk_28 - 1 && a[i] != 0) {
                        a[i] = 0;
                    } else {
                        if (i != 0) {
                            mUnk_29--;
                        }
                        a[mUnk_29] = 0;
                    }
                    mUnk_00.func_v2(32);
                    return 0;
                }
            }
            {
                u32 v;
                u16 *p = func_02097f74(data_020f474c, 17, 0xd50051) + (x + y * 18);
                v = *p;
                mUnk_10->func_ov013_02104918(8, x * 13 + 14, 157 - (y + 1) * 15, 0x400, 15);
                if (v != 0x144 && v != 0x145) {
                    a[mUnk_29] = *p;
                    if (mUnk_29 < mUnk_28 - 1) {
                        mUnk_29 = mUnk_29 + 1;
                    }
                }
                mUnk_00.func_v2(34);
                mUnk_2b = 1;
            }
        }
    }
    return 0;
}

void UnkStruct_021048b0::func_ov013_02104b64() {
    mUnk_10->func_ov013_021049b0();
}

UnkStruct_02104a6c::UnkStruct_02104a6c(Unk02007048B *a) {
    mUnk_2b0 = 0;
    mUnk_2b2 = 0;
    mUnk_2b4 = 0;
    mUnk_2b6 = 0;
    mUnk_2b8 = 15;
    func_020070c8(this, a);
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, 0);
    mUnk_84 |= 1;
}

UnkStruct_02104a6c::~UnkStruct_02104a6c() {}

void UnkStruct_02104a6c::func_ov013_021049ec(s32 a) {
    s16 b;
    Vec3 v;
    if (mUnk_2b7 > 0) {
        mUnk_2b7 = mUnk_2b7 - 1;
        if (mUnk_2b7 == 0) {
            mUnk_84 |= 1;
        }
    }
    b = mUnk_2b2 + a;
    if (b > 0x200) {
        b -= 0x200;
    } else if (b < 0) {
        b += 0x200;
    }
    func_020b1468(&v, (mUnk_2b0 - 128) << 5, (b - 96) << 5, mUnk_2b4);
    func_0200702c(this, &v);
}

void UnkStruct_02104a6c::func_ov013_021049b0() {
    if (mUnk_2b8 != 0) {
        func_020071f8(this, 0, 0, 3, 21, mUnk_2b8, 0);
        func_02007484(this, vfunc_08()[2], 3);
    }
}

void UnkStruct_02104a6c::func_ov013_02104918(u8 a, s32 b, s32 c, s32 d, s8 e) {
    Vec3 v;
    mUnk_2b0 = b;
    mUnk_2b2 = c;
    mUnk_2b4 = d;
    mUnk_2b6 = a;
    mUnk_2b7 = e;
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, mUnk_2b6);
    if (mUnk_2b7 == 0) {
        mUnk_84 |= 1;
    } else {
        mUnk_84 &= ~1;
    }
    func_020b1468(&v, (mUnk_2b0 - 128) << 5, (mUnk_2b2 - 96) << 5, mUnk_2b4);
    func_0200702c(this, &v);
}

UnkStruct_021048e0::UnkStruct_021048e0(u8 *a) : Unk020295fc(32) {
    func_0202a088(this, (s32) a, 0, 1);
    func_0202a148(this, 0);
    func_02029f5c(this, 1);
}

UnkStruct_021048e0::~UnkStruct_021048e0() {}

void func_ov013_02104890(Unk020295fc *a, s8 b, s32 c, s32 d) {
    func_0202a148(a, b);
    func_02029f5c(a, 0);
    func_02029f10(a, c, d);
}

void func_ov013_02104878() {
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}

UnkStruct_02104588::UnkStruct_02104588() {
    Unk020519ccH *p;
    FS_LoadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    DC_FlushAll();
    IC_InvalidateAll();
    func_0201ef40(&(Unk0201f034 &) *this);
    func_0201f0b4(&(Unk0201f034 &) *this, 3);
    func_0201f074(&(Unk0201f034 &) *this, 4);
    func_0201f114(&(Unk0201f034 &) *this, 8);
    func_0201f094(&(Unk0201f034 &) *this, 0x10);
    func_0201f0f4(&(Unk0201f034 &) *this, 0x60);
    func_0201f054(&(Unk0201f034 &) *this, 0x100);
    func_020b6674(data_020f5008, 0x27, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x8008;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x410;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT &= ~3;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x518;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
    reg_G2S_DB_BG0OFS = 0;
    reg_G2S_DB_BG0CNT &= ~3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4208;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x40c;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x510;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    func_020b5600((Unk020b5504 *) data_020f5004, 0x20000, 0x10000);
    func_0201ca90(data_020f18bc, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0x4000, 0x8000,
                  0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    func_0201cff4(data_020f18c0);
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e584(&data_020f18c8->mUnk_08, 3);
    func_0201e584(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 0x46);
    func_020b1074(1, func_ov013_02104878);
    p = func_ov013_02104588_inline(func_020b2118(0x2c));
    data_ov013_021083e4 = p;
    func_020648bc(p->mUnk_0024.mUnk_04, data_ov013_021080ac);
}
