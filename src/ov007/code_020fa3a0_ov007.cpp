#include "ov007/code_020fa3a0_ov007.h"
#include "main/code_01ff8000.h"
#include "main/code_02066774.h"
#include "main/code_02007010.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020075cc.h"
#include "main/code_020070c8.h"
#include "main/code_020b132c.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_02001af4.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea70.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208eb20.h"
#include "main/code_020202dc.h"
#include "main/code_020201f0.h"
#include "main/code_02073eb8.h"
#include "main/code_0209abc0.h"
#include "main/code_02098a3c.h"
#include "main/code_0201950c.h"
#include "main/code_0201800c.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_020b6508.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_020b5504.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "main/code_020b494c.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_020b20e8.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_02047210.h"
#include "main/code_02097160.h"
#include "main/code_0201cf54.h"
#include "main/code_0206450c.h"
#include "main/code_02097e70.h"
#include "main/code_020a2fb4.h"
#include "main/code_020756c4.h"
#include "main/code_02001afc.h"
#include "main/code_0201ce4c.h"
#include "main/code_02085d20.h"
#include "main/code_02001184.h"

#pragma thumb on

static const Vec4 data_ov007_020fb4d8 = {0xc00, -0xc00, -0x1000, 0x1000};
static Vec3 data_ov007_020fb58c[] = {{-0x500, -0x3e0, 0x400}, {0, -0x3e0, 0x400}};
static Vec3 data_ov007_020fb5a4[] = {{0x480, -0x3e0, 0x400}, {0, -0x3e0, 0x400}};
static Vec3 *data_ov007_020fb500[] = {data_ov007_020fb58c, data_ov007_020fb5a4};

inline EffectFadeBase::EffectFadeBase() {
    mUnk_2b6 = 0;
    mUnk_2b8 = 0;
}

inline EffectFadeBase::~EffectFadeBase() {}

inline DistselectPlayer::~DistselectPlayer() {}

inline ModeDistselectInit::~ModeDistselectInit() {}

inline void EffectFadeBase::func_v6() {
    func_020669e0(this);
}

static inline void func_ov007_020fb470_inline(EffectFadeBase *a) {
    if (a->mUnk_2b6 != 0) {
        a->mUnk_2b6--;
        s32 v = a->mUnk_2b6 * 30 / a->mUnk_2b8;
        if (a->mUnk_2ba != 0) {
            v = 30 - v;
        }
        func_020669d0(a, v);
    }
}

inline void EffectFadeBase::func_v4() {
    func_ov007_020fb470_inline(this);
}

DistselectPlayer::DistselectPlayer(s32 b) {
    func_020075f0(&mUnk_2c0, 0, 0);
    mUnk_2d4.z = 0;
    mUnk_2d4.y = mUnk_2d4.z;
    mUnk_2d4.x = mUnk_2d4.y;
    mUnk_2e0 = 0;
    mUnk_2e4 = b;
    mUnk_2e8 = 0x1000;
    mUnk_2ec = 0;
    mUnk_2ed = 0;
    func_020669d8(this, 0x15);
    func_020669d0(this, 0x1e);
    if (b == 0) {
        func_02066aa8(this, "mainmenu/icon_hero.dat");
    } else {
        func_02066aa8(this, "mainmenu/icon_heroine.dat");
    }
    mUnk_2bc = func_02066a98(this, "standObjDesc");
    func_020070c8(this, mUnk_2bc);
    mUnk_84 &= ~1;
    func_0200702c(this, data_ov007_020fb500[mUnk_2e4]);
    mUnk_84 |= 4;
}

void DistselectPlayer::func_v4() {
    func_020fb1e4();
    func_020fb038();
    func_020fafcc();
    func_ov007_020fb470_inline(this);
}

void DistselectPlayer::func_v6() {
    s32 a = func_020669bc(this);
    s8 b = func_020669c4(this);
    if (a != 0) {
        func_020071f8(this, 0, 0, 3, b, a, 0);
        func_02007484(this, vfunc_08()->z, 3);
    }
}

void DistselectPlayer::func_020fb1e4() {
    Vec3 v;
    if (mUnk_2e0 != 0) {
        Vec3 *p = vfunc_08();
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        if (mUnk_2d4.x > v.x) {
            v.x += (mUnk_2d4.x - v.x) / mUnk_2e0;
        } else if (mUnk_2d4.x < v.x) {
            v.x -= (v.x - mUnk_2d4.x) / mUnk_2e0;
        }
        if (mUnk_2d4.y > v.y) {
            v.y += (mUnk_2d4.y - v.y) / mUnk_2e0;
        } else if (mUnk_2d4.y < v.y) {
            v.y -= (v.y - mUnk_2d4.y) / mUnk_2e0;
        }
        mUnk_2e0--;
        func_0200702c(this, &v);
    }
}

void DistselectPlayer::func_020fb0c0(s32 b) {
    Vec3 *t;
    u16 c;
    mUnk_2e0 = 30;
    t = data_ov007_020fb500[mUnk_2e4];
    Vec3 v = *vfunc_08();
    Vec3 w;
    Vec3 x;
    Vec3 y;
    Vec3 z;
    switch (b) {
        case 0:
            c = mUnk_2e0;
            mUnk_2b6 = c;
            mUnk_2b8 = c;
            mUnk_2ba = 1;
        case 1:
            w = t[0];
            func_020b144c(&mUnk_2d4, &w);
            break;
        case 2:
            x = t[0];
            func_020b144c(&mUnk_2d4, &x);
            c = mUnk_2e0;
            mUnk_2b6 = c;
            mUnk_2b8 = c;
            mUnk_2ba = 1;
            break;
        case 3:
            y = t[0];
            func_020b144c(&mUnk_2d4, &y);
            v.z = 0x800;
            func_0200702c(this, &v);
            c = mUnk_2e0;
            mUnk_2b6 = c;
            mUnk_2b8 = c;
            mUnk_2ba = 0;
            break;
        case 4:
            z = t[1];
            func_020b144c(&mUnk_2d4, &z);
            v.z = 0x400;
            func_0200702c(this, &v);
            break;
    }
}

void DistselectPlayer::func_020fb038() {
    if (mUnk_2ec != 0) {
        Vec3 v = *(Vec3 *) &mUnk_70;
        if (mUnk_2ed != 0) {
            v.x -= mUnk_2e8;
            v.y -= mUnk_2e8;
            v.z -= mUnk_2e8;
            mUnk_70 = v.x;
            mUnk_74 = v.y;
            mUnk_78 = v.z;
            mUnk_2ed--;
            if (mUnk_2ed == 0) {
                mUnk_2ec = 0;
            }
            if (mUnk_2ed == 90) {
                func_020075cc(&mUnk_2c0, 0x7fff, 31, 30);
            }
        }
    }
}

void DistselectPlayer::func_020fb00c() {
    mUnk_2ec = 1;
    mUnk_2ed = 150;
    mUnk_2e8 = 16;
    mUnk_70 = 0x1000;
    mUnk_74 = 0x1000;
    mUnk_78 = 0x1000;
}

void DistselectPlayer::func_020fafcc() {
    if (func_01ff90a0(&mUnk_2c0) != 0) {
        u8 b = mUnk_2c0.mUnk_06;
        u16 a = mUnk_2c0.mUnk_00;
        mUnk_8c.mUnk_10 = a;
        mUnk_8c.mUnk_0c = b;
        mUnk_84 |= 0x100;
    }
}

void func_ov007_020fafb4() {
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}

ModeDistselectInit::ModeDistselectInit() {
    func_0201ef40(&(ModeBank &) *this);
    func_0201f0b4(&(ModeBank &) *this, 1);
    func_0201f114(&(ModeBank &) *this, 2);
    func_0201f094(&(ModeBank &) *this, 0x10);
    func_0201f0f4(&(ModeBank &) *this, 0x60);
    func_020b6674(data_020f5008, 0x27, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 0x10, 0x10);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x108;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 2;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x20c;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    func_020b5600((Unk020b5504 *) data_020f5004, 0x20000, 0x10000);
    func_0201ce14(data_020f18bc, 0, 0, 0x4000, 0x8000, 0x8000, 0xc000, 0xc000, 0x10000);
    func_0201cff4(data_020f18c0);
    func_020b1074(1, func_ov007_020fafb4);
}

static inline s32 func_ov007_020fab94_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_ov007_020fab94_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

ModeDistselect::ModeDistselect()
    : mUnk_90d4(0), mUnk_93c4(1), mUnk_96b4(0, 2), mUnk_329c(0), mUnk_3aa0(0), mUnk_3aa4(0) {
    Vec3 v;
    Vec3 w;
    Unk020b4f84 u;
    Vec3 x;
    FSFile f;
    Unk0202ba08B *q;
    mUnk_9724 = 0;
    mUnk_9728 = 0;
    func_02019e10(&mUnk_00ac);
    mUnk_003c.mUnk_40 = 2;
    mUnk_003c.mUnk_30 = data_ov007_020fb4d8.x;
    mUnk_003c.mUnk_34 = data_ov007_020fb4d8.y;
    mUnk_003c.mUnk_38 = data_ov007_020fb4d8.z;
    mUnk_003c.mUnk_3c = data_ov007_020fb4d8.wComponent;
    func_020b1468(&v, 0, 0, 0x1000);
    func_020b49e0(&mUnk_003c, &v);
    func_020b1468(&w, 0, 0, 0);
    x.x = w.x;
    x.y = w.y;
    x.z = w.z;
    func_020b144c(&mUnk_003c.mUnk_10, &x);
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/charmake_back.dat");
    mUnk_3aa0 = func_020b20e8(func_ov007_020fab94_inline2(&f, 1));
    func_020b44a0(&f, mUnk_3aa0, 0);
    DC_FlushRange(mUnk_3aa0, func_020b4554(&f));
    func_020b5148(&u, mUnk_3aa0, func_020b4554(&f));
    q = (Unk0202ba08B *) func_020b4fb0(&u, "charmake_backDesc");
    func_0202b6f4((Unk0202b6cc *) &mUnk_3aa4, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_3aa4, &mUnk_32a0);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3aa4, 3, 0x4000, 0xa0, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_3aa4, q, 3, 0, 0);
    if (func_ov007_020fab94_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    mUnk_90d4.mUnk_84 &= ~1;
    mUnk_93c4.mUnk_84 &= ~1;
}

ModeDistselect::~ModeDistselect() {
    if (mUnk_3aa0 != 0) {
        func_020b20b0(mUnk_3aa0);
        mUnk_3aa0 = 0;
    }
    if (func_02098a3c(data_020f4754, mUnk_329c) != 0) {
        delete mUnk_329c;
    }
    func_020644b8(func_02064494());
    func_020b1074(1, 0);
}

static inline s32 func_ov007_020fa4ac_inline(DistselectPlayer *p) {
    return p->mUnk_2e0 != 0 ? 1 : 0;
}

UnkStruct_0201e8d0B *ModeDistselect::func_v118() {
    func_02098b48(&mUnk_3230);
    switch (mUnk_9728) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
            func_020202dc(this, 0x3c);
            mUnk_9728 = 1;
            break;
        case 1:
            if (func_0202025c(this) != 0) {
                if (func_02020278(this) != 0) {
                    MessageWindow *p;
                    mUnk_329c = func_0209ac38(6, 0xce0001, 0, 0, 0, 0);
                    p = mUnk_329c;
                    p->mUnk_f4 = 0;
                    p->mUnk_f6 = 0;
                    mUnk_9728 = 2;
                }
            }
            break;
        case 2:
            if (func_ov007_020fa4ac_inline(&mUnk_90d4) == 0) {
                if (func_ov007_020fa4ac_inline(&mUnk_93c4) == 0) {
                    if (func_0209ac08(6) == 0) {
                        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                            s32 x = data_020f1878->mUnk_1c.mUnk_02;
                            s32 y = data_020f1878->mUnk_1c.mUnk_04;
                            if (y >= 26 && y <= 126) {
                                if (x >= 48 && x < 116) {
                                    mUnk_9728 = 3;
                                    mUnk_00ac.mUnk_000c = 0;
                                    mUnk_329c = func_0209ac38(6, 0xce0004, 0, 0, 0, 0);
                                    mUnk_90d4.func_020fb0c0(4);
                                    mUnk_93c4.func_020fb0c0(3);
                                    mUnk_009c.func_v2(0x22);
                                } else if (x >= 136 && x < 204) {
                                    mUnk_9728 = 3;
                                    mUnk_00ac.mUnk_000c = 1;
                                    mUnk_329c = func_0209ac38(6, 0xce0005, 0, 0, 0, 0);
                                    mUnk_90d4.func_020fb0c0(3);
                                    mUnk_93c4.func_020fb0c0(4);
                                    mUnk_009c.func_v2(0x22);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 3:
            if (func_ov007_020fa4ac_inline(&mUnk_90d4) == 0) {
                if (func_ov007_020fa4ac_inline(&mUnk_93c4) == 0) {
                    func_0208ee58(&mUnk_96b4, 0x1c, 0x80, 0x60, 30, 0);
                    mUnk_9728 = 4;
                }
            }
            break;
        case 4:
            if (func_0208e8bc(&mUnk_96b4) != 0) {
                s32 r = func_020fa3e8(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (r) {
                    case 14:
                        mUnk_009c.func_v2(0x22);
                        mUnk_9728 = 6;
                        func_0208e938(&mUnk_96b4, (s8) (u8) r, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        mUnk_009c.func_v2(0x20);
                        mUnk_9728 = 5;
                        func_0208e938(&mUnk_96b4, (s8) (u8) r, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 5:
            if (func_0208e8e8(&mUnk_96b4) == 0) {
                if (mUnk_00ac.mUnk_000c == 0) {
                    mUnk_90d4.func_020fb0c0(1);
                    mUnk_93c4.func_020fb0c0(2);
                } else {
                    mUnk_90d4.func_020fb0c0(2);
                    mUnk_93c4.func_020fb0c0(1);
                }
                mUnk_329c = func_0209ac38(6, 0xce0001, 0, 0, 0, 0);
                mUnk_9728 = 2;
            }
            break;
        case 6:
            if (func_0208e8e8(&mUnk_96b4) == 0) {
                func_0209abe0(6);
                if (mUnk_00ac.mUnk_000c == 0) {
                    mUnk_90d4.func_020fb00c();
                } else {
                    mUnk_93c4.func_020fb00c();
                }
                mUnk_9728 = 7;
            }
            break;
        case 7:
            if (func_02098a3c(data_020f4754, mUnk_329c) != 0) {
                delete mUnk_329c;
            }
            if (mUnk_9724 > -0x10000) {
                mUnk_9724 -= 0x222;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 30, mUnk_9724 >> 12);
            } else if (mUnk_90d4.mUnk_2ec == 0 && mUnk_93c4.mUnk_2ec == 0) {
                func_02020214(this, 0x3c);
                func_v85(0x3c);
                mUnk_9728 = 8;
            }
            break;
        case 8:
            if (func_02020278(this) != 0) {
                func_02019d14(data_020f18ac, &mUnk_00ac);
                func_02018188(data_020f18ac);
                return (UnkStruct_0201e8d0B *) data_020f18f8;
            }
            break;
    }
    mUnk_90d4.func_v4();
    mUnk_93c4.func_v4();
    func_0208ea0c(&mUnk_96b4);
    return 0;
}

void ModeDistselect::func_v119() {
    if (mUnk_003c.func_v0() != 0) {
        mUnk_90d4.func_v6();
        mUnk_93c4.func_v6();
        mUnk_003c.func_v1();
    }
}

s32 ModeDistselect::func_020fa3e8(s32 b, s32 c) {
    if (func_0208e8bc(&mUnk_96b4) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            u8 r = func_0208ea70(&mUnk_96b4, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && mUnk_96b4.mUnk_6c == 0) {
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                return 14;
            }
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                return 15;
            }
        }
    }
    return -1;
}

inline void EffectFadeBase::func_v5() {
    func_02066a68(this);
}
