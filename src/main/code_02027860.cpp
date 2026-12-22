#include "main/code_02027860.h"
#include "main/code_02022808.h"
#include "main/code_02027124.h"
#include "main/code_02027f94.h"
#include "main/code_02053f40.h"
#include "main/code_02002970.h"
#include "main/code_0206facc.h"
#include "main/code_0206fd84.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5bec.h"
#include "main/code_020b62ac.h"
#include "main/code_020b494c.h"
#include "main/code_020b132c.h"
#include "main/code_02006fb8.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_02066774.h"
#include "main/code_0206450c.h"
#include "main/code_02006e80.h"
#include "main/code_02028004.h"
#include "main/code_020200e8.h"
#include "main/code_02064494.h"
#include "registers.h"
#include "code_020d3510.h"
#include "code_020d339c.h"

#pragma thumb on

static const s32 data_020dd754[4] = {-0xc00, 0xc00, -0x1000, 0x1000};
static const u16 data_020dd764[16] = {0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff,
                                      0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff};
static char *data_020e62dc[18] = {
    "normalObjDesc", "kakutouObjDesc", "dokuObjDesc",   "jimenObjDesc",  "hikouObjDesc", "musiObjDesc",
    "iwaObjDesc",    "ghostObjDesc",   "haganeObjDesc", "honooObjDesc",  "mizuObjDesc",  "denkiObjDesc",
    "kusaObjDesc",   "kooriObjDesc",   "espObjDesc",    "dragonObjDesc", "akuObjDesc",   0,
};
char data_020e6404[] = "standObjDesc";
char data_020e6414[] = "anchor/anchor_%s.dat";

static inline void func_02027860_inline(Anchor *m) {
    char s[32];
    Unk02027124B *p;
    sprintf(s, data_020e6414, data_020e3ec4[0]);
    p = (Unk02027124B *) m->mUnk_2b0->mUnk_00;
    func_02064494();
    if (p) {
        p->mUnk_52 |= 1;
    }
    func_02066aa8(m, s);
}

static inline void func_02027860_inline2(Vec3 *a, Vec3 *b) {
    Vec3 t;
    t = *b;
    func_020b144c(a, &t);
}

inline Anchor::Anchor() : EffectBase((const void *) 0x898, 0) {
    Vec3 v0;
    Unk02027124B *p;
    func_020b62ac((Unk020b62ac *) func_02006fb8((Unk02006fb8 *) this), 0x2800, 0x200);
    func_020669d8(this, 0x15);
    func_020669d0(this, 0x1e);
    func_02027860_inline(this);
    p = (Unk02027124B *) mUnk_2b0->mUnk_00;
    func_02064494();
    if (p) {
        p->mUnk_52 &= ~1;
    }
    mUnk_2b8 = func_02066a98(this, data_020e6404);
    func_020070c8(this, mUnk_2b8);
    func_020b1468(&v0, 0, 0, 0x800);
    func_0200702c(this, &v0);
}

inline LineFlash::LineFlash() : EffectBase("flash.dat") {
    Vec3 v1;
    func_02006fb8((Unk02006fb8 *) this)->mUnk_00 |= 0x20;
    func_020669d8(this, 0x15);
    func_020669d0(this, 0x1e);
    mUnk_2b8 = func_02066a98(this, "standObjDesc");
    mUnk_2bc = func_02066a98(this, "hideObjDesc");
    func_020070c8(this, mUnk_2b8);
    func_020b1468(&v1, 0, 0, 0x800);
    func_0200702c(this, &v1);
}

CaptureLine::CaptureLine()
    : mUnk_48(0), mUnk_1000(-1), mUnk_1004(-1), mUnk_1008(0), mUnk_100c(0xb000), mUnk_1010(100), mUnk_4c78(0),
      mUnk_4c7c(5), mUnk_4c80(0), mUnk_4c81(0), mUnk_4c82(0), mUnk_4c83(0), mUnk_4c88(0), mUnk_4c8c(0), mUnk_4c90(0),
      mUnk_4c94(0), mUnk_4c98(0), mUnk_4c9c(0), mUnk_4ca0(0, 0, 0), mUnk_4cac(0, 0, 0), mUnk_4da8(0), mUnk_4dac(0),
      mUnk_4db0(0), mUnk_4db4(0), mUnk_4dbc(0), mUnk_55c0(0, 0, 0x400), mUnk_dd48(0), mUnk_dd4c(0),
      mUnk_dd50(-100, -100, 0), mUnk_dd5c(0) {
    Vec3 v2;
    Vec3 v3;
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    mUnk_e1c8 = 0;
    mUnk_e1cc = 0;
    mUnk_e1d0 = 0;
    mUnk_e1d4.x = mUnk_e1d4.y = mUnk_e1d4.z = 0;
    mUnk_e1e0.x = mUnk_e1e0.y = mUnk_e1e0.z = 0;
    mUnk_e1ec.x = mUnk_e1ec.y = mUnk_e1ec.z = 0;
    mUnk_e2a8 = 0;
    mUnk_e2ac = 1;
    mUnk_e2b0 = 0;
    mUnk_e2b4 = 0;
    mUnk_e2b8 = 0;
    mUnk_e2bc = 0;
    mUnk_e2c0 = 0;
    mUnk_e3b0 = 2;
    mUnk_e3b4 = 3;
    mUnk_e3b8 = 0;
    mUnk_e3bc = 0;
    mUnk_e3c0 = 1;
    mUnk_e3c4 = 0;
    mUnk_e3c8 = 4;
    mUnk_0004.mUnk_40 = 2;
    mUnk_0004.mUnk_30 = data_020dd754[0];
    mUnk_0004.mUnk_34 = data_020dd754[1];
    mUnk_0004.mUnk_38 = data_020dd754[2];
    mUnk_0004.mUnk_3c = data_020dd754[3];
    func_020b1468(&v2, 0, 0, 0x1000);
    func_020b49e0(&mUnk_0004, &v2);
    func_020b1468(&v3, 0, 0, 0);
    func_02027860_inline2(&mUnk_0004.mUnk_10, &v3);
    func_020b46d8(&f, "line.dat");
    mUnk_48 = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, mUnk_48, 0);
    DC_FlushRange(mUnk_48, func_020b4554(&f));
    func_020b5124(&u);
    func_020b5148(&u, mUnk_48, func_020b4554(&f));
    for (i = 0; i < 18; i++) {
        mUnk_004c[i] = data_020e62dc[i] ? (u32) func_020b4fb0(&u, data_020e62dc[i]) : 0;
    }
    for (i = 0; i < 18; i++) {
        if (mUnk_004c[i]) {
            func_020b5f7c((Unk020b60f8 *) &mUnk_0094[i], (s32) ((Unk02007048B *) mUnk_004c[i])->mUnk_0c->mUnk_00,
                          ((Unk02007048B *) mUnk_004c[i])->mUnk_0c->mUnk_04);
            func_020b5fcc((Unk020b60f8 *) &mUnk_0094[i], 3, ((Unk02007048B *) mUnk_004c[i])->mUnk_08->mUnk_00->mUnk_00,
                          ((Unk02007048B *) mUnk_004c[i])->mUnk_08->mUnk_00->mUnk_04, 0, 0);
        }
    }
    func_020b5f7c((Unk020b60f8 *) &mUnk_0094[18], (s32) data_020dd764, 0x20);
    mUnk_4c86 = 0;
    mUnk_4c84 = mUnk_4c86;
    func_020d342c(mUnk_0400, 0, 0xc00);
    func_020d342c(mUnk_1014, 0, 0x3c00);
    func_020d342c(mUnk_4c14, 0, 100);
    func_020d342c(mUnk_4cb8, 0, 0x78);
    func_020d342c(mUnk_4d30, 0, 0x78);
    func_020d342c(mUnk_4dc0, 0, 0x800);
    func_020d342c(&pad_e2c4, 0, 0xec);
    func_020d342c(mUnk_de78, 0, 0xc8);
    for (i = 0; i < 5; i++) {
        mUnk_4c14[i].mUnk_00 = -1;
    }
    mUnk_55cc.mUnk_84 |= 1;
    mUnk_5888.mUnk_84 |= 1;
    ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
    reg_G2_BG3CNT |= 0x40;
    mUnk_e3cc = func_020200e8(data_020f18c8);
    func_020273bc(this, 0, 0, 0);
    if ((f.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f);
    }
}
