#include "ov005/code_020fa3a0_ov005.h"
#include "main/code_02001af4.h"
#include "main/code_02007010.h"
#include "main/code_01ff8000.h"
#include "main/code_020070c8.h"
#include "main/code_02002274.h"
#include "main/code_020020d4.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b62ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_02097f4c.h"
#include "main/code_02073eb8.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020021e8.h"
#include "main/code_020b132c.h"
#include "main/code_020b1064.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_020b5504.h"
#include "main/code_020b6508.h"
#include "main/code_0201f150.h"
#include "main/code_020b2624.h"
#include "main/code_020b2760.h"
#include "main/code_0200140c.h"
#include "main/code_020aef18.h"
#include "main/code_0208cca4.h"
#include "main/code_020644a0.h"
#include "main/code_02064494.h"
#include "main/code_0201800c.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_0202a088.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_02096248.h"
#include "main/code_02097160.h"
#include "main/code_020b46d8.h"
#include "code_020c4954.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "main/code_020194b0.h"
#include "main/code_0201cf54.h"
#include "main/code_0206450c.h"
#include "main/code_0206facc.h"
#include "main/code_0209b0fc.h"
#include "main/code_020b2690.h"
#include "main/code_02098a3c.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"
#include "main/code_02006e80.h"
#include "main/code_020b494c.h"
#include "main/code_020201f0.h"
#include "main/code_0202b678.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea0c.h"
#include "main/code_0208ea70.h"
#include "main/code_0208e938.h"
#include "main/code_0208eb20.h"
#include "main/code_0209abc0.h"
#include "main/code_02097e5c.h"
#include "main/code_02097e70.h"
#include "code_020c833c.h"
#include "main/code_020756c4.h"
#include "main/code_02085d20.h"

#pragma thumb on

static const Unk020fd690 data_ov005_020fd690 = {0xc00, -0xc00, -0x1000, 0x1000};

static u32 data_ov005_020fd6c0[] = {0xce0010};
static Unk020fd6c4 data_ov005_020fd6c4[] = {{"mainmenu/charmake_eisuu.dat", "charmake_eisuuDesc"}};
static Unk020fd6e4 data_ov005_020fd6e4[] = {{175, 189, 3}, {271, 285, 3}};
static u16 data_ov005_020fd760[] = {0x184, 0x196, 0x19c, 0x1a4, 0x1b6, 0x1bc, 0};
static UnkStruct_020e89dc data_ov005_020fd780[] = {{0, "font10x11.dat", (s32) "ptbl10x11.dat", 10, 14}};
static u32 data_ov005_020fd8d4[] = {0xce0006, 0xce0007, 0xce0008, 0xce0009, 0xce000a, 0xce000b, 0xce000c, 0xce000d};
static char data_ov005_020fdd84[] = "standObjDesc";
static char data_ov005_020fdd94[] = "menubg/menu_toumei.dat";
static char data_ov005_020fddac[] = "menu_toumeiDesc";
static Unk020fd6e4 data_ov005_020fd8f4[] = {
    {139, 162, 2}, {164, 169, 2}, {175, 189, 3}, {235, 258, 2}, {260, 265, 2}, {271, 285, 3},
};

static inline s32 func_020fcac8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020fcac8_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

inline Billboard::Billboard() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Billboard::~Billboard() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

inline Billboard::Billboard(Unk02007048B *b) {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
    func_020070c8(this, b);
}

inline NameselectPlayerS::SubEffect::SubEffect(Unk02007048B *a) : Billboard(a) {}

NameselectPlayer::NameselectPlayer(u8 a) : mUnk_2b0(0) {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a == 0) {
        func_020b45b8(&f, "mainmenu/icon_hero.dat");
    } else {
        func_020b45b8(&f, "mainmenu/icon_heroine.dat");
    }
    mUnk_2b0 = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_2b0, 0);
    DC_FlushRange(mUnk_2b0, func_020b4554(&f));
    func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
    func_020070c8(this, (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdd84));
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

NameselectPlayer::~NameselectPlayer() {
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}

void func_ov005_020fd4a0(NameselectPlayer *a) {
    func_01ff8b04(a);
}

void func_ov005_020fd468(NameselectPlayer *a) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    a->vfunc_0c();
}

NameselectPlayerS::NameselectPlayerS(u8 a) : mUnk_2b0(0), mUnk_2b4(0), mUnk_2c8(a), mUnk_2cc(0), mUnk_2cd(0) {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_2c8 == 0) {
        func_020b45b8(&f, "player/hero");
    } else {
        func_020b45b8(&f, "player/heroine");
    }
    mUnk_2b0 = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_2b0, 0);
    DC_FlushRange(mUnk_2b0, func_020b4554(&f));
    func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
    mUnk_2d0[0] = (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_2d0[1] = (Unk02007048B *) func_020b4fb0(&u, "stand2ObjDesc");
    mUnk_2d0[2] = (Unk02007048B *) func_020b4fb0(&u, "poseObjDesc");
    mUnk_2d0[3] = (Unk02007048B *) func_020b4fb0(&u, "pose_koObjDesc");
    func_ov005_020fd08c(this, 0);
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

NameselectPlayerS::~NameselectPlayerS() {
    if (mUnk_2b4 != 0) {
        delete mUnk_2b4;
        mUnk_2b4 = 0;
    }
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}

NameselectPlayerS::SubEffect::~SubEffect() {}

void func_ov005_020fd190(NameselectPlayerS *a) {
    func_01ff8b04(a);
    if (a->mUnk_2cd != 0) {
        a->mUnk_2cd--;
        if (a->mUnk_2cd == 0) {
            a->mUnk_2b8.func_v2(18);
        }
    }
    if (a->mUnk_2b4 != 0) {
        func_01ff8b04(a->mUnk_2b4);
        if (func_020020d4(&a->mUnk_2b4->mUnk_2a0, a->mUnk_2b4->mUnk_30) != 0) {
            delete a->mUnk_2b4;
            a->mUnk_2b4 = 0;
        }
    }
}

void func_ov005_020fd148(NameselectPlayerS *a) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    a->vfunc_0c();
    if (a->mUnk_2b4 != 0) {
        func_ov005_020fd03c(a->mUnk_2b4);
    }
}

void func_ov005_020fd08c(NameselectPlayerS *a, s32 b) {
    NameselectPlayerS::SubEffect *p;
    a->mUnk_2cc = b;
    func_020070c8(a, a->mUnk_2d0[a->mUnk_2cc]);
    if (b == 2) {
        if (a->mUnk_2c8 == 0) {
            a->mUnk_2cd = 150;
        } else {
            a->mUnk_2cd = 135;
        }
        if (a->mUnk_2d0[3] != 0) {
            p = new NameselectPlayerS::SubEffect(a->mUnk_2d0[3]);
            a->mUnk_2b4 = p;
            func_0200702c(a->mUnk_2b4, a->vfunc_08());
        }
    }
}

void func_ov005_020fd03c(NameselectPlayerS::SubEffect *a) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    a->vfunc_0c();
}

NameselectSetString::NameselectSetString(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk02007048B *t;
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/charmake_cursor.dat");
    mUnk_1c = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_1c, 0);
    DC_FlushRange(mUnk_1c, func_020b4554(&f));
    func_020b5148(&u, mUnk_1c, func_020b4554(&f));
    t = (Unk02007048B *) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_10 = new NameselectSetString::NameselectCursor(t);
    mUnk_14 = new NameselectSetString::NameselectCursor(t);
    mUnk_18 = new NameselectSetString::NameselectCursor(t);
    func_ov005_020fcea0(a);
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

NameselectSetString::~NameselectSetString() {
    if (mUnk_10 != 0) {
        delete mUnk_10;
    }
    if (mUnk_14 != 0) {
        delete mUnk_14;
    }
    if (mUnk_18 != 0) {
        delete mUnk_18;
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

void NameselectSetString::func_ov005_020fcea0(s32 a) {
    mUnk_20 = a;
    mUnk_21 = 0;
    mUnk_22 = 0;
    mUnk_24 = 0;
    mUnk_25 = 0;
    mUnk_10->func_ov005_020fc8f0(8, 0, 0, 0x400, 0);
    mUnk_14->func_ov005_020fc8f0(8, 0, 0, 0x400, 0);
    mUnk_18->func_ov005_020fc8f0(1, 0, 0, 0x800, 0);
    mUnk_18->mUnk_2b2 = 31;
    mUnk_23 = 0;
}

s32 func_ov005_020fcac8(NameselectSetString *a, u16 *b) {
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    s32 k;
    u16 w;
    u16 *p;
    u16 *q;
    u16 *r;
    UnkStruct_020f1878 *s;
    a->mUnk_10->func_ov005_020fc9a4();
    a->mUnk_14->func_ov005_020fc9a4();
    a->mUnk_18->func_ov005_020fc9a4();
    a->mUnk_24 = 0;
    a->mUnk_25 = 0;
    a->mUnk_14->func_ov005_020fc8f0(8, 97 + a->mUnk_21 * 11, 150, 0x400, -1);
    i = a->mUnk_21;
    if (i == a->mUnk_20 - 1 && b[i] != 0) {
        a->mUnk_18->func_ov005_020fc8f0(7, 96, 150, 0x800, -1);
    } else {
        a->mUnk_18->func_ov005_020fc8f0(i, 96, 150, 0x800, -1);
    }
    if (a->mUnk_23 == 0) {
        return 0;
    }
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        s = data_020f1878;
        x = (u32) (s->mUnk_1c.mUnk_02 - 12) / 13;
        y = (u32) (s->mUnk_1c.mUnk_04 - 99) / 15;
        if (x >= 0 && x < 18 && y >= 0 && y < 5) {
            if (x >= 14 && x <= 17) {
                if (y == 4) {
                    a->mUnk_10->func_ov005_020fc8f0(9, 195, 106 - (y + 1) * 15, 0x400, 15);
                    i = a->mUnk_21;
                    if (i != 0) {
                        for (j = i; j >= 0; j--) {
                            if (b[j] != 0 && b[j] != 32) {
                                break;
                            }
                        }
                        if (j < 0) {
                            for (; i >= 0; i--) {
                                b[i] = 0;
                            }
                            a->mUnk_21 = 0;
                            a->mUnk_24 = 1;
                        }
                    } else {
                        a->mUnk_24 = 1;
                    }
                    a->mUnk_00.func_v2(34);
                    return 1;
                }
                if (y == 3) {
                    a->mUnk_10->func_ov005_020fc8f0(9, 195, 106 - (y + 1) * 15, 0x400, 15);
                    a->mUnk_24 = 1;
                    i = a->mUnk_21;
                    if (i == a->mUnk_20 - 1 && b[i] != 0) {
                        b[i] = 0;
                    } else {
                        if (i != 0) {
                            a->mUnk_21--;
                        }
                        b[a->mUnk_21] = 0;
                    }
                    a->mUnk_00.func_v2(32);
                    return 0;
                }
            }
            if (x >= 6 && x <= 9) {
                a->mUnk_10->func_ov005_020fc8f0(9, 90, 106 - (y + 1) * 15, 0x400, 15);
                if (y == 4) {
                    b[a->mUnk_21] = 32;
                    if (a->mUnk_21 < a->mUnk_20 - 1) {
                        a->mUnk_21 = a->mUnk_21 + 1;
                    }
                    a->mUnk_00.func_v2(34);
                    a->mUnk_24 = 1;
                    return 0;
                }
            }
            p = func_02097f74(data_020f474c, 21, data_ov005_020fd6c0[a->mUnk_22]);
            if (data_020f18ac->mUnk_0003 == 1 && a->mUnk_22 == 2) {
                for (k = 0; k < data_ov005_020fd760[k]; k++) {
                    p[k + 57] = data_ov005_020fd760[k];
                }
            }
            q = &p[x + y * 18];
            w = *q;
            a->mUnk_10->func_ov005_020fc8f0(8, x * 13 + 14, 105 - (y + 1) * 15, 0x400, 15);
            if ((u16) (w + 0xfebc) <= 1) {
                i = a->mUnk_21;
                if (i != 0) {
                    if (i != a->mUnk_20 - 1 || b[i] == 0) {
                        i--;
                    }
                    if (w == 0x144) {
                        j = 0;
                        r = &b[i];
                        for (; j < 6; j++) {
                            u16 v = *r;
                            if (data_ov005_020fd8f4[j].mUnk_00 <= v && v <= data_ov005_020fd8f4[j].mUnk_02) {
                                s32 m = (v - data_ov005_020fd8f4[j].mUnk_00) % data_ov005_020fd8f4[j].mUnk_04;
                                if (m < data_ov005_020fd8f4[j].mUnk_04) {
                                    *r += 1 - m;
                                }
                                break;
                            }
                        }
                        if (*r == 230) {
                            *r = 0x134;
                        }
                    } else {
                        j = 0;
                        r = &b[i];
                        for (; j < 2; j++) {
                            u16 v = *r;
                            if (data_ov005_020fd6e4[j].mUnk_00 <= v && v <= data_ov005_020fd6e4[j].mUnk_02) {
                                s32 m = (v - data_ov005_020fd6e4[j].mUnk_00) % data_ov005_020fd6e4[j].mUnk_04;
                                if (m < data_ov005_020fd6e4[j].mUnk_04) {
                                    *r += 2 - m;
                                }
                                break;
                            }
                        }
                    }
                }
            } else {
                b[a->mUnk_21] = *q;
                if (a->mUnk_21 < a->mUnk_20 - 1) {
                    a->mUnk_21 = a->mUnk_21 + 1;
                }
            }
            a->mUnk_00.func_v2(34);
            a->mUnk_24 = 1;
        }
    }
    return 0;
}

void func_ov005_020fcab0(NameselectSetString *a) {
    a->mUnk_10->func_ov005_020fc968();
    a->mUnk_14->func_ov005_020fc968();
    a->mUnk_18->func_ov005_020fc968();
}

NameselectSetString::NameselectCursor::NameselectCursor(Unk02007048B *b) {
    mUnk_2b0 = 0;
    mUnk_2b2 = 15;
    func_020070c8(this, b);
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, mUnk_2b0);
    mUnk_84 |= 1;
}

NameselectSetString::NameselectCursor::~NameselectCursor() {}

void NameselectSetString::NameselectCursor::func_ov005_020fc9a4() {
    if (mUnk_2b1 > 0) {
        mUnk_2b1--;
        if (mUnk_2b1 == 0) {
            mUnk_84 |= 1;
        }
    }
}

void NameselectSetString::NameselectCursor::func_ov005_020fc968() {
    if (mUnk_2b2 != 0) {
        func_020071f8(this, 0, 0, 3, 21, mUnk_2b2, 0);
        func_02007484(this, vfunc_08()->z, 3);
    }
}

void NameselectSetString::NameselectCursor::func_ov005_020fc8f0(s8 a, s32 b, s32 c, s32 d, s8 e) {
    Vec3 v;
    mUnk_2b0 = a;
    mUnk_2b1 = e;
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, mUnk_2b0);
    if (mUnk_2b1 == 0) {
        mUnk_84 |= 1;
    } else {
        mUnk_84 &= ~1;
    }
    func_020b1468(&v, (b - 128) << 5, (c - 96) << 5, d);
    func_0200702c(this, &v);
}

void func_ov005_020fc8d8() {
    *(u32 *) ((u8 *) &data_027c0000 + 0x3ff8) |= 1;
}

ModeNameselectInit::ModeNameselectInit() {
    func_0201ef40(&(Unk0201f034 &) *this);
    func_0201f0b4(&(Unk0201f034 &) *this, 1);
    func_0201f114(&(Unk0201f034 &) *this, 2);
    func_0201f074(&(Unk0201f034 &) *this, 4);
    func_0201f094(&(Unk0201f034 &) *this, 0x10);
    func_0201f0f4(&(Unk0201f034 &) *this, 0x60);
    func_0201f054(&(Unk0201f034 &) *this, 0x100);
    func_020b6674(data_020f5008, 0x27, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    func_020b6714(data_020f5008, 0x55, 1);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 0x10, 0x10);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x110;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 2;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x218;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x104;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x208;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x310;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    func_020b5600((Unk020b5504 *) data_020f5004, 0x20000, 0x10000);
    func_0201ca90(data_020f18bc, 0, 0, 0x4000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0, 0, 0x4000, 0x8000,
                  0x8000, 0x10000, 0x10000, 0x18000);
    func_0201cff4(data_020f18c0);
    func_020b1074(1, func_ov005_020fc8d8);
}

inline ModeNameselectInit::~ModeNameselectInit() {}

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    data_020f3988 = 0;
}

inline HSN::HeapExpBuf::HeapExpBuf(u32 a)
    : std::auto_ptr<u8>(static_cast<u8 *>(func_020b20e8(a))), HeapExp((u32 *) get(), a) {}

inline HSN::HeapExpBuf::~HeapExpBuf() {}

inline HSN::HeapExp::~HeapExp() {}

inline HSN::HeapExpBase::~HeapExpBase() {}

inline HSN::HeapBase::~HeapBase() {}

inline HSN::ObjLinkM<HSN::HeapBase>::~ObjLinkM() {
    func_v8();
}

inline HSN::ObjLinkM<HSN::HeapBase>::Mgr::~Mgr() {}

ModeNameselect::ModeNameselect()
    : mUnk_158(0x3d000), mUnk_190(0), mUnk_1194(0), mUnk_1198(0), mUnk_119c(0), mUnk_11c4(0) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *x;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1a00;
    Unk020aef18E l(&mUnk_158);
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/menu_syoumei2.dat");
    mUnk_1194 = (u8 *) func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_1194, 0);
    DC_FlushRange(mUnk_1194, func_020b4554(&f));
    func_020b5148(&u, mUnk_1194, func_020b4554(&f));
    x = (Unk0202ba08B *) func_020b4fb0(&u, "menu_syoumei2Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_119c, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_119c, mUnk_194);
    func_0202b5c8((Unk0202ba08 *) &mUnk_119c, 5, 0x4000, 0x100, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_119c, x, 5, 0, 0);
    func_020b45b8(&f, "mainmenu/menu_syoumei1.dat");
    mUnk_1198 = (u8 *) func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_1198, 0);
    DC_FlushRange(mUnk_1198, func_020b4554(&f));
    func_020b5148(&u, mUnk_1198, func_020b4554(&f));
    x = (Unk0202ba08B *) func_020b4fb0(&u, "menu_syoumei1Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_11c4, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_11c4, mUnk_194 + 0x800);
    func_0202b5c8((Unk0202ba08 *) &mUnk_11c4, 7, 0x8000, 0xc0, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_11c4, x, 7, 0, 0);
    if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
        func_020b45b8(&f, "mainmenu/icon_hero2.dat");
    } else {
        func_020b45b8(&f, "mainmenu/icon_heroine2.dat");
    }
    mUnk_11ec = (u8 *) func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_11ec, 0);
    DC_FlushRange(mUnk_11ec, func_020b4554(&f));
    func_020b5148(&u, mUnk_11ec, func_020b4554(&f));
    x = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_11f0 = new Obj(32);
    func_0202a088(mUnk_11f0, (s32) x, 2, 1);
    func_0202a148(mUnk_11f0, 0);
    func_02029ee4(mUnk_11f0, 1);
    func_02029f10(mUnk_11f0, 204, 115);
    func_02029f1c(mUnk_11f0, 1);
    func_020b45b8(&f, "mainmenu/icon_clip.dat");
    mUnk_11f4 = (u8 *) func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_11f4, 0);
    DC_FlushRange(mUnk_11f4, func_020b4554(&f));
    func_020b5148(&u, mUnk_11f4, func_020b4554(&f));
    x = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_11f8 = new Obj(32);
    func_0202a088(mUnk_11f8, (s32) x, 1, 1);
    func_0202a148(mUnk_11f8, 0);
    func_02029ee4(mUnk_11f8, 0);
    func_02029f10(mUnk_11f8, 223, 18);
    func_02029f1c(mUnk_11f8, 1);
    func_ov005_020fbdbc(31);
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

ModeNameselect::~ModeNameselect() {
    func_020b1074(1, 0);
    if (mUnk_1194 != 0) {
        func_020b20b0(mUnk_1194);
    }
    if (mUnk_1198 != 0) {
        func_020b20b0(mUnk_1198);
    }
    if (mUnk_11ec != 0) {
        func_020b20b0(mUnk_11ec);
    }
    if (mUnk_11f4 != 0) {
        func_020b20b0(mUnk_11f4);
    }
    if (mUnk_11f0 != 0) {
        delete mUnk_11f0;
    }
    if (mUnk_11f8 != 0) {
        delete mUnk_11f8;
    }
    if (mUnk_190 != 0) {
        delete mUnk_190;
    }
    func_020644b8(func_02064494());
}

UnkStruct_0201e8d0B *ModeNameselect::func_v118() {
    volatile u32 a;
    u32 b;
    u32 c;
    s32 d;
    func_02098b48(&mUnk_ec);
    b = (u32) &mUnk_158;
    a = func_0200140c((u32 *) data_020f1864, &b);
    d = mUnk_190->func_v2();
    c = a;
    func_0200140c((u32 *) data_020f1864, &c);
    if (d != mUnk_190->func_v6()) {
        if (d == 26) {
            func_02018058(data_020f18ac);
            return (UnkStruct_0201e8d0B *) data_020f18f8;
        }
        func_ov005_020fbdbc(d);
    }
    return 0;
}

void ModeNameselect::func_v119() {
    mUnk_190->func_v3();
}

void ModeNameselect::func_ov005_020fbdbc(s32 a) {
    Unk0208ccecB u;
    func_0208ccec(&u);
    if (mUnk_190 != 0) {
        mUnk_190->func_v8((Unk020700dc *) &u);
        delete mUnk_190;
    }
    {
        Unk020aef18E l(&mUnk_158);
        switch (a) {
            case 31:
                mUnk_190 = (UnkStruct_020fbf4cC *) new MenuNameselectFirst(*(Unk020737c8D *) &u);
                break;
            case 32:
                mUnk_190 = (UnkStruct_020fbf4cC *) new MenuNameselectInput(*(Unk020737c8D *) &u);
                break;
            case 33:
                mUnk_190 = (UnkStruct_020fbf4cC *) new MenuNameselectConfirm(*(Unk020737c8D *) &u);
                break;
            case 34:
                mUnk_190 = (UnkStruct_020fbf4cC *) new MenuNameselectFinish(*(Unk020737c8D *) &u);
                break;
        }
    }
}

MenuNameselectBase::MenuNameselectBase(const Unk020737c8D &a)
    : MenuBase(a), mUnk_15e8(0), mUnk_15ec(0), mUnk_15f0(0), mUnk_1618(0) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *q;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1a00;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/menu_syoumei4.dat");
    mUnk_15e8 = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_15e8, 0);
    DC_FlushRange(mUnk_15e8, func_020b4554(&f));
    func_020b5148(&u, mUnk_15e8, func_020b4554(&f));
    q = (Unk0202ba08B *) func_020b4fb0(&u, "menu_syoumei4Desc");
    q->mUnk_04->mUnk_04 = 0x20;
    func_0202b6f4((Unk0202ba08 *) &mUnk_15f0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_15f0, mUnk_05e8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_15f0, 2, 0x8000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_15f0, q, 2, 0, 0);
    func_020b45b8(&f, "mainmenu/menu_syoumei3.dat");
    mUnk_15ec = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_15ec, 0);
    DC_FlushRange(mUnk_15ec, func_020b4554(&f));
    func_020b5148(&u, mUnk_15ec, func_020b4554(&f));
    q = (Unk0202ba08B *) func_020b4fb0(&u, "menu_syoumei3Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_1618, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_1618, mUnk_0de8);
    func_0202b5c8((Unk0202ba08 *) &mUnk_1618, 3, 0x8000, 0xc0, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_1618, q, 3, 0, 0);
    func_ov005_020fb75c();
    func_020202dc(this, 30);
    func_02020294(this, 30);
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuNameselectBase::~MenuNameselectBase() {
    if (mUnk_15e8 != 0) {
        func_020b20b0(mUnk_15e8);
    }
    if (mUnk_15ec != 0) {
        func_020b20b0(mUnk_15ec);
    }
}

s32 MenuNameselectBase::func_v2() {
    return func_v26();
}

void MenuNameselectBase::func_ov005_020fb75c() {
    s32 i = 0;
    s32 a24 = 0;
    s32 a32 = 0;
    s32 a40 = 0;
    s32 a48 = 0;
    s32 a44 = 1;
    s32 a52 = 1;
    s32 a56 = 0;
    s32 a60 = 0;
    s32 a64 = 0;
    u16 m = 1;
    FSFile f;
    FSFile f2;
    Unk020f4fd0 *g;
    Unk020f4fd0 *g2;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    UnkStruct_020e89dc *e2;
    UnkStruct_020e89dc *h2;
    Unk02096248B *r;
    Unk02096248B *r2;
    s32 s;
    s32 s2;
    s32 j;
    s32 n;
    u32 n2;
    const char *u;
    u16 *x;
    for (i = 0; i < 8; i++) {
        func_02096610(&mUnk_05c4, 22, 2, mUnk_0044);
        g = data_020f4fd0;
        if (g->mUnk_00 == 0) {
            e = data_ov005_020fd780;
            for (j = a24; j < 1; j++) {
                h = &data_ov005_020fd780[j];
                if (h->mUnk_00 == 0) {
                    e = h;
                    break;
                }
            }
            r = (Unk02096248B *) ::operator new(12);
            if (r != 0) {
                u8 b = e->mUnk_0d;
                s = e->mUnk_08;
                u = e->mUnk_04;
                r->mUnk_08 = e->mUnk_0c;
                r->mUnk_09 = b;
                func_020b46d8(&f, u);
                n = func_020b4554(&f);
                r->mUnk_00 = (u8 *) func_020b20e8(n);
                func_020b44a0(&f, r->mUnk_00, a32);
                DC_FlushRange(r->mUnk_00, n);
                func_020b45b8(&f, (const char *) s);
                n2 = func_020b4554(&f);
                r->mUnk_04 = (u8 *) func_020b20e8(n2);
                func_020b44a0(&f, r->mUnk_04, a40);
                DC_FlushRange(r->mUnk_04, n2);
                if ((f.mStat & 0x10) != 0 ? a44 : a48) {
                    FS_CloseFile(&f);
                }
            }
            g->mUnk_00 = r;
        }
        func_02096468(&mUnk_05c4, g->mUnk_00);
        func_02096608(&mUnk_05c4, a52, 2, a56);
        mUnk_05c4.mUnk_00 &= ~2;
        x = func_02097f74(data_020f474c, 21, data_ov005_020fd8d4[i]);
        func_020965f8(&mUnk_05c4, 2, a60);
        func_020965e8(&mUnk_05c4, a64, 3);
        func_02096524(&mUnk_05c4);
        func_020965c8(&mUnk_05c4, x);
        DC_FlushRange(mUnk_05c4.mUnk_04, mUnk_05c4.mUnk_08);
        u32 *w = mUnk_05c4.mUnk_04;
        func_020c4a8c(w, m * 32 + func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_15f0)),
                      mUnk_05c4.mUnk_08);
        m += 44;
    }
    func_02096610(&mUnk_05c4, 9, 2, mUnk_0044);
    g2 = data_020f4fd0;
    if (g2->mUnk_00 == 0) {
        e2 = data_ov005_020fd780;
        for (j = 0; j < 1; j++) {
            h2 = &data_ov005_020fd780[j];
            if (h2->mUnk_00 == 0) {
                e2 = h2;
                break;
            }
        }
        r2 = (Unk02096248B *) ::operator new(12);
        if (r2 != 0) {
            u8 b = e2->mUnk_0d;
            s2 = e2->mUnk_08;
            u = e2->mUnk_04;
            r2->mUnk_08 = e2->mUnk_0c;
            r2->mUnk_09 = b;
            func_020b46d8(&f2, u);
            n = func_020b4554(&f2);
            r2->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f2, r2->mUnk_00, 0);
            DC_FlushRange(r2->mUnk_00, n);
            func_020b45b8(&f2, (const char *) s2);
            n2 = func_020b4554(&f2);
            r2->mUnk_04 = (u8 *) func_020b20e8(n2);
            func_020b44a0(&f2, r2->mUnk_04, 0);
            DC_FlushRange(r2->mUnk_04, n2);
            if (func_020fcac8_inline(&f2) != 0) {
                FS_CloseFile(&f2);
            }
        }
        g2->mUnk_00 = r2;
    }
    func_02096468(&mUnk_05c4, g2->mUnk_00);
    func_020965f8(&mUnk_05c4, 2, 0);
    func_020965e8(&mUnk_05c4, 0, 3);
    func_02096524(&mUnk_05c4);
    func_020965c8(&mUnk_05c4, (u16 *) ((u8 *) &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]] + 2));
    DC_FlushRange(mUnk_05c4.mUnk_04, mUnk_05c4.mUnk_08);
    {
        u32 *w = mUnk_05c4.mUnk_04;
        func_020c4a8c(w, m * 32 + func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_15f0)),
                      mUnk_05c4.mUnk_08);
    }
}

s32 MenuNameselectFirst::func_v26() {
    if (mUnk_1644 == 0) {
        if (mUnk_1640 != 0) {
            mUnk_1640--;
        } else if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0 ||
                   (func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
            mUnk_0004.func_v2(33);
            func_v4();
        }
    } else if (func_v5() != 0) {
        return 32;
    }
    return 31;
}

s32 MenuNameselectFirst::func_v5() {
    return func_02020278(this);
}

void MenuNameselectFirst::func_v4() {
    func_02020214(this, 10);
    mUnk_1644 = 1;
}

MenuNameselectInput::MenuNameselectInput(const Unk020737c8D &a)
    : MenuBase(a), mUnk_1044(0), mUnk_1048(0), mUnk_104c(0), mUnk_1074(0), mUnk_109c(0), mUnk_10a0(7), mUnk_1128(0),
      mUnk_112c(600), mUnk_114e(0), mUnk_114f(0) {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    func_020b6714(data_020f5008, 87, 0);
    vu16 z = 0;
    MIi_CpuClear16(z, mUnk_112e, 32);
    func_ov005_020fadd4(0);
    Unk0209a3a8 s;
    s.mUnk_00 = 2;
    s.mUnk_04 = 12;
    s.mUnk_08 = 5;
    s.mUnk_0c = 10;
    s.mUnk_10 = 2;
    Unk0209a610B t = {1, 5, 15};
    s.mUnk_14 = t;
    Unk0209a610B u = {3, 5, 15};
    s.mUnk_20 = u;
    s.mUnk_2c = 0;
    s.mUnk_30 = 0;
    mUnk_109c = ::new (::operator new(0x10c)) MessageWindow(&s);
    func_02099c90(mUnk_109c, 1, 0);
    MessageWindow *p = mUnk_109c;
    p->mUnk_57 = 1;
    p->mUnk_58 = 0;
    mUnk_109c->mUnk_8e = 0;
    MessageWindow *q = mUnk_109c;
    q->mUnk_f4 = 0;
    q->mUnk_f6 = 0;
    Unk0209a610B c = {1, 7, 0};
    func_02097e5c(mUnk_109c, c);
    mUnk_109c->func_v0();
    func_02097ed8(mUnk_109c, 0);
    mUnk_10c8.mUnk_40 = 2;
    mUnk_10c8.mUnk_30 = data_ov005_020fd690.mUnk_00;
    mUnk_10c8.mUnk_34 = data_ov005_020fd690.mUnk_04;
    mUnk_10c8.mUnk_38 = data_ov005_020fd690.mUnk_08;
    mUnk_10c8.mUnk_3c = data_ov005_020fd690.mUnk_0c;
    Vec3 v;
    Vec3 w;
    Vec3 y;
    Vec3 x;
    func_020b1468(&v, 0, 0, 0x1000);
    func_020b49e0(&mUnk_10c8, &v);
    func_020b1468(&w, 0, 0, 0);
    x.x = w.x;
    x.y = w.y;
    x.z = w.z;
    func_020b144c(&mUnk_10c8.mUnk_10, &x);
    func_020b1468(&y, -0x800, 0x400, 0x400);
    mUnk_1128 = new NameselectPlayerS(data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000);
    mUnk_1128->mUnk_84 &= ~1;
    func_0200702c(mUnk_1128, &y);
    mUnk_1128->mUnk_2a0.mUnk_0f &= ~1;
    func_ov005_020fd08c(mUnk_1128, 0);
    func_020202dc(this, 10);
}

MenuNameselectInput::~MenuNameselectInput() {
    if (func_02098a3c(data_020f4754, mUnk_109c) != 0) {
        MessageWindow *p = mUnk_109c;
        if (p != 0) {
            p->MessageWindow::~MessageWindow();
            ::operator delete(p);
        }
    }
    if (mUnk_1128 != 0) {
        delete mUnk_1128;
    }
    if (mUnk_1044 != 0) {
        func_020b20b0(mUnk_1044);
    }
    if (mUnk_1048 != 0) {
        func_020b20b0(mUnk_1048);
    }
    func_020b6714(data_020f5008, 87, 2);
}

s32 MenuNameselectInput::func_v2() {
    if (mUnk_114f != 0) {
        if (func_v5() != 0) {
            return 33;
        }
        return 32;
    }
    if (mUnk_1128 != 0) {
        switch (mUnk_1128->mUnk_2cc) {
            case 0:
                mUnk_112c--;
                if (mUnk_112c == 0) {
                    mUnk_112c = 600;
                    func_ov005_020fd08c(mUnk_1128, 1);
                }
                break;
            case 1:
                if (func_020020d4(&mUnk_1128->mUnk_2a0, mUnk_1128->mUnk_30) != 0) {
                    func_ov005_020fd08c(mUnk_1128, 0);
                }
                break;
        }
        func_ov005_020fd190(mUnk_1128);
    }
    s32 r = func_ov005_020fcac8(&mUnk_10a0, mUnk_112e);
    switch (mUnk_114e) {
        case 0:
            if (func_02020278(this) != 0) {
                mUnk_10a0.mUnk_23 = 1;
                mUnk_114e = 1;
            }
            break;
        case 1:
            if (r != 0) {
                if (mUnk_112e[0] == 0) {
                    u16 *p;
                    s32 i;
                    if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
                        p = func_02097f74(data_020f474c, 21, 0xce0011);
                    } else {
                        p = func_02097f74(data_020f474c, 21, 0xce0012);
                    }
                    for (i = 0; p[i] != 0; i++) {
                        mUnk_112e[i] = p[i];
                    }
                    mUnk_10a0.mUnk_21 = 6;
                }
                s32 j;
                u16 *q = mUnk_112e;
                Unk020194b0 *e = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]];
                for (j = 0; j < 16; j++) {
                    (&e->mUnk_002)[j] = *q++;
                }
                *OFFSET_PTR(u16, e, 32) = 0;
                func_ov005_020fd08c(mUnk_1128, 2);
                mUnk_10a0.mUnk_23 = 0;
                mUnk_114e = 2;
            }
            if (mUnk_10a0.mUnk_25 != 0) {
                func_ov005_020fadd4(mUnk_10a0.mUnk_22);
                mUnk_112c = 600;
            }
            if (mUnk_10a0.mUnk_24 != 0) {
                mUnk_109c->func_v0();
                if (mUnk_112e[0] != 0) {
                    func_02099e3c(mUnk_109c, (s32) mUnk_112e);
                    Unk0209a610B c = {1, 7, 0};
                    func_02097e5c(mUnk_109c, c);
                }
                mUnk_112c = 600;
            }
            break;
        case 2:
            if (func_020020d4(&mUnk_1128->mUnk_2a0, mUnk_1128->mUnk_30) != 0) {
                mUnk_1128->mUnk_2a0.mUnk_0f |= 1;
                func_v4();
            }
            break;
        default:
            break;
    }
    return 32;
}

void MenuNameselectInput::func_v3() {
    if (mUnk_10c8.func_v0() != 0) {
        if (mUnk_1128 != 0) {
            func_ov005_020fd148(mUnk_1128);
        }
        func_ov005_020fcab0(&mUnk_10a0);
        mUnk_10c8.func_v1();
    }
}

s32 MenuNameselectInput::func_v5() {
    return func_02020278(this);
}

void MenuNameselectInput::func_v4() {
    func_02020214(this, 10);
    mUnk_114f = 1;
}

void MenuNameselectInput::func_ov005_020fadd4(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    u32 n;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_1044 == 0) {
        func_020b45b8(&f, data_ov005_020fdd94);
        mUnk_1044 = func_020b20e8(func_020fcac8_inline2(&f, 1));
        func_020b44a0(&f, mUnk_1044, 0);
        DC_FlushRange(mUnk_1044, func_020b4554(&f));
        func_020b5148(&u, mUnk_1044, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fddac);
        func_0202b6f4((Unk0202ba08 *) &mUnk_104c, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_104c, pad_0042);
        func_0202b5c8((Unk0202ba08 *) &mUnk_104c, 2, 0x2c00, 32, 0x800);
        func_0202b708((Unk0202ba08 *) &mUnk_104c, p, 2, 0, 0);
    }
    if (mUnk_1048 == 0) {
        n = 0;
        if (func_020b45b8(&f, data_ov005_020fd6c4[0].mUnk_00) != 0) {
            u32 z = 0;
            if (func_020b4554(&f) > z) {
                n = func_020b4554(&f);
            }
        }
        mUnk_1048 = func_020b20e8(((n >> 2) + 1) << 2);
    }
    func_020b45b8(&f, data_ov005_020fd6c4[a].mUnk_00);
    func_020b44a0(&f, mUnk_1048, 0);
    DC_FlushRange(mUnk_1048, func_020b4554(&f));
    func_020b5148(&u, mUnk_1048, func_020b4554(&f));
    Unk0202ba08B *q = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fd6c4[a].mUnk_04);
    q->mUnk_08->mUnk_04 = 32;
    func_0202b6f4((Unk0202ba08 *) &mUnk_1074, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_1074, pad_0042 + 0x800);
    func_0202b5c8((Unk0202ba08 *) &mUnk_1074, 3, 0x8000, 128, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_1074, q, 3, 0, 0);
    if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 1) {
        s32 t = (s32) q->mUnk_08->mUnk_00;
        func_020b6674(data_020f5008, 54, t + 32, (*func_0202b678((Unk0202ba08 *) &mUnk_1074))->mUnk_00, 32);
    }
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuNameselectConfirm::MenuNameselectConfirm(const Unk020737c8D &a)
    : MenuBase(a), mUnk_1044(0), mUnk_1048(0), mUnk_104c(0), mUnk_1074(0), mUnk_109c(0), mUnk_10a0(0, 2), mUnk_1174(0),
      mUnk_1178(0) {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    func_020b6714(data_020f5008, 87, 0);
    func_ov005_020fa6fc();
    mUnk_1110.mUnk_40 = 2;
    mUnk_1110.mUnk_30 = data_ov005_020fd690.mUnk_00;
    mUnk_1110.mUnk_34 = data_ov005_020fd690.mUnk_04;
    mUnk_1110.mUnk_38 = data_ov005_020fd690.mUnk_08;
    mUnk_1110.mUnk_3c = data_ov005_020fd690.mUnk_0c;
    Vec3 v;
    Vec3 w;
    Vec3 y;
    Vec3 x;
    func_020b1468(&v, 0, 0, 0x1000);
    func_020b49e0(&mUnk_1110, &v);
    func_020b1468(&w, 0, 0, 0);
    x.x = w.x;
    x.y = w.y;
    x.z = w.z;
    func_020b144c(&mUnk_1110.mUnk_10, &x);
    mUnk_1170 = new NameselectPlayer(data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000);
    func_020b1468(&y, 0, -0x3e0, 0x400);
    func_0200702c(mUnk_1170, &y);
    func_020202dc(this, 10);
}

MenuNameselectConfirm::~MenuNameselectConfirm() {
    if (mUnk_1044 != 0) {
        func_020b20b0(mUnk_1044);
    }
    if (mUnk_1048 != 0) {
        func_020b20b0(mUnk_1048);
    }
    if (func_02098a3c(data_020f4754, mUnk_109c) != 0) {
        MessageWindow *p = mUnk_109c;
        if (p != 0) {
            p->MessageWindow::~MessageWindow();
            ::operator delete(p);
        }
    }
    if (mUnk_1170 != 0) {
        delete mUnk_1170;
    }
    func_020b6714(data_020f5008, 87, 2);
}

s32 MenuNameselectConfirm::func_v2() {
    func_ov005_020fd4a0(mUnk_1170);
    func_0208ea0c(&mUnk_10a0);
    switch (mUnk_1178) {
        case 0:
            if (func_02020278(this) != 0) {
                mUnk_109c = func_0209ac38(6, 0xce0003, 0, 0, 0, 0);
                func_02099b40(mUnk_109c, 2);
                MessageWindow *q = mUnk_109c;
                q->mUnk_f4 = 0;
                q->mUnk_f6 = 0;
                mUnk_1178 = 1;
            }
            break;
        case 1:
            if (func_0209ac08(6) == 0) {
                func_0208ee58(&mUnk_10a0, 28, 128, 96, 30, 0);
                mUnk_1178 = 2;
            }
            break;
        case 2: {
            s32 r = func_ov005_020fa66c(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
            switch (r) {
                case 14:
                    mUnk_0004.func_v2(33);
                    mUnk_1178 = 3;
                    func_0208e938(&mUnk_10a0, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    mUnk_1174 = 34;
                    break;
                case 15:
                    mUnk_0004.func_v2(32);
                    mUnk_1178 = 3;
                    func_0208e938(&mUnk_10a0, (signed char) (u8) r, 6, 6, 2, 10, 5);
                    mUnk_1174 = 32;
                    break;
            }
            break;
        }
        case 3:
            if (func_0208e8e8(&mUnk_10a0) == 0) {
                func_0209abe0(6);
                func_v4();
            }
            break;
        case 4:
            if (func_02098a3c(data_020f4754, mUnk_109c) != 0) {
                MessageWindow *p = mUnk_109c;
                if (p != 0) {
                    p->MessageWindow::~MessageWindow();
                    ::operator delete(p);
                }
            }
            if (func_v5() != 0) {
                return mUnk_1174;
            }
            break;
    }
    return 33;
}

void MenuNameselectConfirm::func_v3() {
    if (mUnk_1110.func_v0() != 0) {
        if (mUnk_1170 != 0) {
            func_ov005_020fd468(mUnk_1170);
        }
        mUnk_1110.func_v1();
    }
}

s32 MenuNameselectConfirm::func_v5() {
    return func_02020278(this);
}

void MenuNameselectConfirm::func_v4() {
    func_02020214(this, 10);
    mUnk_1178 = 4;
}

void MenuNameselectConfirm::func_ov005_020fa6fc() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_1044 == 0) {
        func_020b45b8(&f, data_ov005_020fdd94);
        mUnk_1044 = func_020b20e8(func_020fcac8_inline2(&f, 1));
        func_020b44a0(&f, mUnk_1044, 0);
        DC_FlushRange(mUnk_1044, func_020b4554(&f));
        func_020b5148(&u, mUnk_1044, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4fb0(&u, data_ov005_020fddac);
        func_0202b6f4((Unk0202ba08 *) &mUnk_104c, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_104c, pad_0042);
        func_0202b5c8((Unk0202ba08 *) &mUnk_104c, 2, 0x2c00, 32, 0x800);
        func_0202b708((Unk0202ba08 *) &mUnk_104c, p, 2, 0, 0);
    }
    if (mUnk_1048 == 0) {
        func_020b45b8(&f, "mainmenu/charmake_back.dat");
        mUnk_1048 = func_020b20e8(func_020fcac8_inline2(&f, 1));
        func_020b44a0(&f, mUnk_1048, 0);
        DC_FlushRange(mUnk_1048, func_020b4554(&f));
        func_020b5148(&u, mUnk_1048, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4fb0(&u, "charmake_backDesc");
        func_0202b6f4((Unk0202ba08 *) &mUnk_1074, 0x400);
        func_0202b688((Unk0202ba08 *) &mUnk_1074, pad_0042 + 0x800);
        func_0202b5c8((Unk0202ba08 *) &mUnk_1074, 3, 0x8000, 128, 0x400);
        func_0202b708((Unk0202ba08 *) &mUnk_1074, p, 3, 0, 0);
    }
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 MenuNameselectConfirm::func_ov005_020fa66c(s32 a, s32 b) {
    if (func_0208e8bc(&mUnk_10a0) != 0) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            s32 r = func_0208ea70(&mUnk_10a0, a, b);
            if (r != -1) {
                return r;
            }
        }
        if (data_020e50e0 == 1 && mUnk_10a0.mUnk_6c == 0) {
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

MenuNameselectFinish::MenuNameselectFinish(const Unk020737c8D &a) : MenuNameselectBase(a) {
    Unk020b4f84 u;
    FSFile f;
    s32 x;
    mUnk_1658 = 120;
    mUnk_165c = 0;
    mUnk_1660 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/icon_syoumei.dat");
    mUnk_1640 = func_020b20e8(func_020fcac8_inline2(&f, 1));
    func_020b44a0(&f, mUnk_1640, 0);
    DC_FlushRange(mUnk_1640, func_020b4554(&f));
    func_020b5148(&u, mUnk_1640, func_020b4554(&f));
    x = (s32) func_020b4fb0(&u, data_ov005_020fdd84);
    mUnk_1644 = new Obj(64);
    func_0202a088(mUnk_1644, x, 1, 1);
    func_0202a148(mUnk_1644, 0);
    func_02029ee4(mUnk_1644, 3);
    func_02029f10(mUnk_1644, 210, 148);
    func_02029f5c(mUnk_1644, 1);
    func_020202dc(this, 10);
    if (func_020fcac8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MenuNameselectFinish::~MenuNameselectFinish() {
    if (mUnk_1640 != 0) {
        func_020b20b0(mUnk_1640);
    }
    if (mUnk_1644 != 0) {
        delete mUnk_1644;
    }
}

s32 MenuNameselectFinish::func_v26() {
    if (mUnk_1660 == 0) {
        switch (mUnk_165c) {
            case 0:
                mUnk_1658--;
                if (mUnk_1658 == 0) {
                    mUnk_165c = 1;
                    mUnk_1658 = 120;
                    func_02029f5c(mUnk_1644, 0);
                    mUnk_1648.func_v2(107);
                }
                break;
            case 1:
                mUnk_1658--;
                if (mUnk_1658 == 0) {
                    func_v4();
                }
                break;
        }
    } else if (func_v5() != 0) {
        return 26;
    }
    return 34;
}

s32 MenuNameselectFinish::func_v5() {
    if (func_02020278(this) != 0) {
        if (func_0202025c(this) != 0) {
            return 1;
        }
    }
    return 0;
}

void MenuNameselectFinish::func_v4() {
    func_02020214(this, 30);
    func_020201f0(this, 30);
    mUnk_1660 = 1;
}

s32 MenuNameselectFinish::func_v6() {
    return 34;
}

void MenuNameselectBase::func_v3() {}

s32 MenuNameselectConfirm::func_v6() {
    return 33;
}

s32 MenuNameselectInput::func_v6() {
    return 32;
}

s32 MenuNameselectFirst::func_v6() {
    return 31;
}

inline MenuNameselectFirst::~MenuNameselectFirst() {}
