#include "ov013/code_020fa3a0_ov013.h"
#include "ov013/code_02106fa0.h"
#include "ov015/code_02108400.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b62ac.h"
#include "main/code_02029ee4.h"
#include "main/code_01ff8000.h"
#include "main/code_02007010.h"
#include "main/code_02007484.h"
#include "main/code_02006fb8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "code_020c6fb0.h"
#include "registers.h"
#include "main/code_02007048.h"
#include "main/code_020070c8.h"
#include "main/code_02001af4.h"
#include "code_020c7d94.h"
#include "main/code_02006e80.h"
#include "main/code_020b2bfc.h"
#include "main/code_020020d4.h"
#include "main/code_020b132c.h"
#include "main/code_020b2bd4.h"
#include "main/code_020021e8.h"
#include "main/code_020b7ac8.h"
#include "main/code_020071f8.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "file_archive_access_7.h"
#include "main/code_020519cc.h"
#include "main/code_0200568c.h"
#include "main/code_0206facc.h"
#include "main/code_0208fc40.h"
#include "main/code_02001650.h"
#include "main/code_0202a088.h"
#include "main/code_0201f034.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201dba4.h"
#include "main/code_020b5504.h"
#include "main/code_020b494c.h"
#include "code_020cc1b8.h"
#include "main/code_02097f4c.h"
#include "main/code_020b6508.h"
#include "main/code_020b1064.h"
#include "main/code_02064824.h"
#include "main/code_02029f5c.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "main/code_0201f150.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_0201cf54.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"
#include "main/code_0209ade8.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "code_020c8100.h"
#include "main/code_0202ba08.h"
#include "main/code_02098a3c.h"
#include "main/code_02001afc.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0206bfb4.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "code_020c833c.h"
#include "main/code_0202b678.h"
#include "main/code_020295fc.h"
#include "main/code_02096248.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "code_020c4954.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "ov015/code_0210a354.h"
#include "ov013/code_020fa000.h"
#include "main/code_020201f0.h"
#include "main/code_020346f0.h"
#include "main/code_0209abc0.h"
#include "main/code_02001418.h"
#include "main/code_0201950c.h"
#include "ov015/code_02108000.h"
#include "main/code_020b0aa8.h"
#include "main/code_020cf000.h"
#include "main/code_02012ef4.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "main/code_020d93b4.h"

static ModeCommu *data_ov013_021083e0;
static Unk020519ccH *data_ov013_021083e4;

static const Unk0210922c data_ov013_0210702c = {{0x16, 1, 0, 0x15}, 0, 0};

inline Billboard::Billboard() {
    func_020b6494(&mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

inline Billboard::~Billboard() {
    func_020b6480(&mUnk_8c);
    func_020b6480((Unk02007558 *) &mUnk_3c);
}

void func_ov013_02106f20(u32 a) {
    data_ov013_021083e0->func_ov013_020fa704(a);
}

void CommuAntennaObj::vfunc_08() {
    s32 a = -1;
    if (mUnk_4d != 0) {
        switch (mUnk_4c) {
            case 0:
                a = func_ov015_0210842c();
                break;
            case 1:
                if (func_ov015_02108d04() != 0) {
                    a = func_ov015_02108ea4();
                }
                break;
        }
    }
    if (a < 0) {
        a = 0;
    }
    func_0202a148(this, a);
}

void CommuAntennaObj::func_ov013_02106eb8(u8 a) {
    mUnk_4d = a;
    if (a == 0) {
        func_02029f10(this, 0, 0xe0);
    }
}

static u16 data_ov013_02107060[] = L" ";

static char data_ov013_0210711c[] = "standObjDesc";

static char data_ov013_021071bc[] = "biribiriObjDesc";

static char *data_ov013_02107064[] = {data_ov013_0210711c, "actionObjDesc"};

static char *data_ov013_0210706c[] = {data_ov013_0210711c, "seikouObjDesc"};

static char *data_ov013_02107074[] = {data_ov013_0210711c, data_ov013_021071bc};

static UnkStruct_020e89dc data_ov013_0210718c[] = {{0, "font10x11.dat", (s32) "ptbl10x11.dat", 0x0a, 0x0e}};

static u32 data_ov013_021071cc[] = {0x00d50011, 0x00d50012, 0x00d50013, 0x00d50014};

static char data_ov013_021072a8[] = "mainmenu/menu_rnet1.dat";

static char data_ov013_0210734c[] = "mainmenu/menu_rnet5_up1.dat";

static char data_ov013_02107368[] = "mainmenu/menu_rnet5_up2.dat";

static char *data_ov013_02107460[] = {
    "walkObjDesc",  "runObjDesc",        "hurimukiObjDesc", "kyorokyoroObjDesc", "mitsuketaObjDesc",
    "junbiObjDesc", data_ov013_021071bc, "yattaObjDesc",    "zannenObjDesc",
};

static Unk021074ac data_ov013_021074ac[] = {
    {0, 0},
    {"mainmenu/menu_haishin.dat", "mainmenu/menu_haishin_b.dat"},
    {data_ov013_021072a8, 0},
    {data_ov013_0210734c, data_ov013_02107368},
    {"mainmenu/menu_rnet9_up1.dat", "mainmenu/menu_rnet9_up2.dat"},
    {data_ov013_0210734c, "mainmenu/password2.dat"},
};

static u16 data_ov013_021074dc[] = L"Recover the Precious Egg!";

static Unk0210570cB data_ov013_02107510[8] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},    {3, 0, 0, 0},    {2, 0x32, 30, 21},
    {0, 0x32, 0, 0},    {2, 0x32, 30, 0}, {0, 0x32, 0, 0}, {6, 0, 0, 0},
};

static Unk0210570cB data_ov013_02107570[8] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},    {3, 0, 0, 0},    {2, 0x1e, 30, 30},
    {0, 0x1e, 0, 0},    {2, 0x1e, 30, 0}, {0, 0x1e, 0, 0}, {7, 0, 2, 0},
};

static Unk021075d0 data_ov013_021075d0[] = {
    {0x00d5001c, 0x00d5001d}, {0x00d5001c, 0x00d5001e}, {0x00d5001c, 0x00d5001f}, {0x00d5001c, 0x00d50020},
    {0x00d5001c, 0x00d50021}, {0x00d5001c, 0x00d50022}, {0x00d5001c, 0x00d50023}, {0x00d5001c, 0x00d50024},
    {0x00d5001c, 0x00d50025}, {0x00d50029, 0x00d5002a}, {0x00d5002d, 0x00d5002e}, {0x00d5002d, 0x00d50031},
    {0x00d50035, 0x00d50036}, {0x00d5002d, 0x00d50039},
};

static Unk0210570cB data_ov013_02107640[26] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},      {3, 0, 0, 0}, {3, 0, 910, 0},  {0, 1, 0, 0},   {3, 0, 1820, 0},
    {0, 1, 0, 0},       {3, 0, 3641, 0},    {0, 1, 0, 0}, {3, 0, 6372, 0}, {0, 1, 0, 0},   {3, 0, 10012, 0},
    {0, 1, 0, 0},       {3, 0, 64625, 0},   {0, 1, 0, 0}, {3, 0, 910, 0},  {0, 1, 0, 0},   {3, 0, 0, 0},
    {0, 0x26, 0, 0},    {1, 0, 4608, 3712}, {0, 8, 0, 0}, {4, 0, 0, 361},  {5, 0, 0, 146}, {1, 0, 3264, 4928},
    {0, 0xc, 0, 0},     {8, 0, 0, 0},
};

static Unk0210570cB data_ov013_02107778[29] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0}, {3, 0, 0, 0},       {0, 0x258, 0, 0}, {1, 4, 4160, 4064}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4064, 4160}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 4064}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {1, 4, 4064, 4160}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4128, 4080}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4080, 4128}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {6, 0, 0, 0},
};

static Unk0210570cB data_ov013_021078d4[29] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0}, {3, 0, 0, 0},       {0, 0x12c, 0, 0}, {1, 4, 4288, 3840}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 3840, 4288}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4224, 3904}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {1, 4, 3904, 4224}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4160, 3968}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 3968, 4160}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {6, 0, 0, 0},
};

static Unk0210570cB data_ov013_02107c18[54] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},      {3, 0, 0, 0},       {0, 0x12c, 0, 0},   {1, 4, 4288, 3840},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3840, 4288}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 4224, 3904}, {0, 4, 0, 0},       {1, 4, 4096, 4096},
    {0, 4, 0, 0},       {1, 4, 3904, 4224}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 3968}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3968, 4160},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {0, 0x10, 0, 0},    {1, 4, 4288, 3840},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3840, 4288}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 4224, 3904}, {0, 4, 0, 0},       {1, 4, 4096, 4096},
    {0, 4, 0, 0},       {1, 4, 3904, 4224}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 3968}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3968, 4160},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {6, 0, 0, 0},
};

static Unk0210570cB *data_ov013_02107260[] = {
    data_ov013_02107778, data_ov013_021078d4, data_ov013_02107c18,
    data_ov013_02107510, data_ov013_02107570, data_ov013_02107640,
};

static char data_ov013_02107ea0[] = "scenariolist";

static char data_ov013_02107f10[] = "mainmenu/menu_saveblack.dat";
static char data_ov013_02107ec8[] = "mainmenu/menu_rnet5.dat";

static char data_ov013_02107ee0[] = "mainmenu/menu_rnet6.dat";

static char data_ov013_02108050[] = "mainmenu/menu_rnet4.dat";

static inline s32 func_ov013_02100398_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_ov013_02100398_inline() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_ov013_0210718c;
        for (i = 0; i < 1; i++) {
            h = &data_ov013_0210718c[i];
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
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (const char *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_ov013_02100398_inline2(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline u32 func_ov013_02106d74_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

CommuCharCtrl::CommuChar::CommuChar(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    mUnk_2b0 = 0;
    mUnk_2d8 = 0;
    mUnk_2dc = 0;
    mUnk_2e0 = 0;
    mUnk_2e4 = 0;
    mUnk_2e8 = 0;
    mUnk_2e9 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a == 0) {
        func_020b45b8(&f, "mainmenu/DLplusle.dat");
    } else {
        func_020b45b8(&f, "mainmenu/DLminun.dat");
    }
    mUnk_2b0 = func_020b20e8(func_ov013_02106d74_inline(&f, 1));
    func_020b44a0(&f, mUnk_2b0, 0);
    DC_FlushRange(mUnk_2b0, func_020b4554(&f));
    func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
    for (i = 0; i < 9; i++) {
        mUnk_2b4[i] = (Unk02007048B *) func_020b4fb0(&u, data_ov013_02107460[i]);
    }
    *(u32 *) func_02006fb8((Unk02006fb8 *) this) |= 0x20;
    func_ov013_02106bc0(mUnk_2e8);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

CommuCharCtrl::CommuChar::~CommuChar() {
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}

void CommuCharCtrl::CommuChar::func_ov013_02106c2c() {
    if (mUnk_2e9 != 0) {
        Vec3 v = *vfunc_08();
        if (v.x > mUnk_2d8) {
            v.x -= mUnk_2e0;
            if (v.x <= mUnk_2d8) {
                v.x = mUnk_2d8;
            }
        } else if (v.x < mUnk_2d8) {
            v.x += mUnk_2e0;
            if (v.x >= mUnk_2d8) {
                v.x = mUnk_2d8;
            }
        }
        if (v.y > mUnk_2dc) {
            v.y -= mUnk_2e4;
            if (v.y <= mUnk_2dc) {
                v.y = mUnk_2dc;
            }
        } else if (v.y < mUnk_2dc) {
            v.y += mUnk_2e4;
            if (v.y >= mUnk_2dc) {
                v.y = mUnk_2dc;
            }
        }
        if (v.x == mUnk_2d8 && v.y == mUnk_2dc) {
            mUnk_2e9 = 0;
        }
        func_0200702c(this, &v);
    }
    func_01ff8b04(this);
}

void CommuCharCtrl::CommuChar::func_ov013_02106be8() {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    func_02007484(this, -vfunc_08()->y, 3);
}

void CommuCharCtrl::CommuChar::func_ov013_02106bc0(s8 a) {
    mUnk_2e8 = a;
    func_02007048(this);
    func_020070c8(this, mUnk_2b4[mUnk_2e8]);
}

void CommuCharCtrl::CommuChar::func_ov013_02106b24(s32 b, s32 c, s32 d) {
    Vec3 v = *vfunc_08();
    if (v.x >= b) {
        func_ov013_02106b00(0);
    } else {
        func_ov013_02106b00(1);
    }
    s32 e = v.x - b;
    if (e < 0) {
        e = -e;
    }
    v.x = e;
    e = v.y - c;
    if (e < 0) {
        e = -e;
    }
    v.y = e;
    mUnk_2e9 = 1;
    mUnk_2d8 = b;
    mUnk_2dc = c;
    mUnk_2e0 = d * v.x / (v.x + v.y) + 1;
    mUnk_2e4 = d * v.y / (v.x + v.y) + 1;
}

void CommuCharCtrl::CommuChar::func_ov013_02106b00(s32 a) {
    if (a != 0) {
        mUnk_70 = -0x1000;
        mUnk_74 = 0x1000;
        mUnk_78 = 0x1000;
    } else {
        mUnk_70 = 0x1000;
        mUnk_74 = 0x1000;
        mUnk_78 = 0x1000;
    }
}

s32 CommuCharCtrl::CommuChar::func_ov013_02106a84(s32 a, s32 b) {
    if (mUnk_2ea == 1) {
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            Vec3 v = *vfunc_08();
            v.x = (v.x >> 5) + 128;
            v.y = 96 - (v.y >> 5);
            if (a >= v.x - 16 && a <= v.x + 16 && b >= v.y - 48 && b <= v.y) {
                return 1;
            }
        }
    }
    return 0;
}

UnkStruct_02106a30::UnkStruct_02106a30() {
    s32 i;
    s32 t = OS_GetTickLo();
    mUnk_00 = new Unk020b2bfc(t | 1);
    for (i = 0; i < 2; i++) {
        mUnk_04[i] = new CommuCharCtrl::CommuChar(i);
        mUnk_0c[i] = 0;
        mUnk_0e[i] = 0;
    }
}

UnkStruct_02106a30::~UnkStruct_02106a30() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (mUnk_04[i] != 0) {
            delete mUnk_04[i];
        }
    }
    delete mUnk_00;
}

void UnkStruct_02106a30::func_ov013_02106878(s32 a, s32 b) {
    s32 i;
    s32 c = 0;
    CommuCharCtrl::CommuChar *p;
    for (i = 0; i < 2; i++) {
        switch (mUnk_0c[i]) {
            case 2:
                if (mUnk_04[i]->func_ov013_02106a84(a, b) != 0) {
                    func_ov013_02106340(3, i);
                    break;
                }
            case 1:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 3 ||
                        func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                        func_ov013_02106340(2, i);
                    }
                }
                break;
            case 3:
                if (func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                    func_ov013_02106340(mUnk_0e[i], i);
                }
                break;
            case 4:
                if (mUnk_04[i]->func_ov013_02106a84(a, b) != 0) {
                    func_ov013_02106340(3, i);
                    break;
                }
                p = mUnk_04[i];
                if (p->mUnk_2e9 == 0) {
                    if ((s8) p->mUnk_2e8 == 3) {
                        if (func_020020d4(&p->mUnk_2a0, p->mUnk_30) == 0) {
                            break;
                        }
                    }
                    func_ov013_02106340(4, i);
                }
                break;
            case 5:
                if (func_020020d4(&mUnk_04[i]->mUnk_2a0, mUnk_04[i]->mUnk_30) != 0) {
                    func_ov013_02106340(6, i);
                }
                break;
            case 6:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 5) {
                        func_ov013_02106340(6, i);
                    }
                }
                break;
            case 7:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 6) {
                        func_ov013_02106340(7, i);
                    }
                }
                break;
            case 10:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    func_ov013_02106340(c, i);
                }
                break;
        }
        mUnk_04[i]->func_ov013_02106c2c();
    }
}

void UnkStruct_02106a30::func_ov013_0210685c() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_04[i]->func_ov013_02106be8();
    }
}

void UnkStruct_02106a30::func_ov013_02106840(s32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_ov013_02106340(a, i);
    }
}

static inline void func_ov013_02106340_inline(Vec3 *a, Vec3 *b) {
    Vec3 c;
    c.x = b->x;
    c.y = b->y;
    c.z = b->z;
    func_020b144c(a, &c);
}

void UnkStruct_02106a30::func_ov013_02106340(s32 a, s32 b) {
    s32 e;
    s32 f;
    s32 g;
    s32 j;
    s32 k;
    Vec3 v;
    Vec3 w;
    s32 h;
    s32 i;
    v.x = v.y = v.z = 0;
    w.x = w.y = w.z = 0;
    mUnk_0e[b] = mUnk_0c[b];
    mUnk_0c[b] = a;
    switch (mUnk_0c[b]) {
        case 0:
            mUnk_04[b]->mUnk_2e9 = 0;
            break;
        case 1:
            if (b == 0) {
                v.x = -0x1000;
                v.y = -0x400;
                v.z = 0x400;
                func_0200702c(mUnk_04[b], &v);
                mUnk_04[b]->func_ov013_02106b24(-0x700, -0x400, 32);
            } else {
                v.x = 0x1000;
                v.y = -0x400;
                v.z = 0x400;
                func_0200702c(mUnk_04[b], &v);
                mUnk_04[b]->func_ov013_02106b24(0x700, -0x400, 32);
            }
            mUnk_04[b]->func_ov013_02106bc0(1);
            mUnk_04[b]->mUnk_2ea = 1;
            break;
        case 2:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                f = mUnk_04[1]->mUnk_2d8;
                g = mUnk_04[1]->mUnk_2dc;
                func_ov013_02106340_inline(&w, mUnk_04[1]->vfunc_08());
            } else {
                f = mUnk_04[0]->mUnk_2d8;
                g = mUnk_04[0]->mUnk_2dc;
                func_ov013_02106340_inline(&w, mUnk_04[0]->vfunc_08());
            }
            for (i = 0; i < 10; i++) {
                h = (func_020b2bd4(mUnk_00, 5) * 44 - 96) << 5;
                e = (func_020b2bd4(mUnk_00, 4) * 24 - 44) << 5;
                if (func_ov013_02106228(v.x, v.y, h, e, w.x, v.y, f, g) == 0) {
                    break;
                }
            }
            if (i == 10 || v.x == h) {
                mUnk_04[b]->mUnk_2e9 = 0;
                mUnk_04[b]->func_ov013_02106bc0(3);
            } else {
                s32 d = v.x - h;
                if (d < 0) {
                    d = -d;
                }
                if (d > 0x800) {
                    mUnk_04[b]->func_ov013_02106b24(h, e, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                } else {
                    mUnk_04[b]->func_ov013_02106b24(h, e, 8);
                    mUnk_04[b]->func_ov013_02106bc0(0);
                }
            }
            break;
        case 3:
            mUnk_04[b]->func_ov013_02106bc0(2);
            mUnk_04[b]->mUnk_2e9 = 0;
            break;
        case 4:
            if ((s8) mUnk_04[b]->mUnk_2e8 != 3) {
                mUnk_04[b]->mUnk_2e9 = 0;
                mUnk_04[b]->func_ov013_02106bc0(3);
            } else {
                func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
                if (b == 0) {
                    j = mUnk_04[1]->mUnk_2d8;
                    k = mUnk_04[1]->mUnk_2dc;
                    func_ov013_02106340_inline(&w, mUnk_04[1]->vfunc_08());
                } else {
                    j = mUnk_04[0]->mUnk_2d8;
                    k = mUnk_04[0]->mUnk_2dc;
                    func_ov013_02106340_inline(&w, mUnk_04[0]->vfunc_08());
                }
                for (i = 0; i < 10; i++) {
                    h = (func_020b2bd4(mUnk_00, 5) * 44 - 96) << 5;
                    e = (func_020b2bd4(mUnk_00, 4) * 24 - 44) << 5;
                    if (func_ov013_02106228(v.x, v.y, h, e, w.x, v.y, j, k) == 0) {
                        break;
                    }
                }
                if (i == 10 || v.x == h) {
                    mUnk_04[b]->mUnk_2e9 = 0;
                    mUnk_04[b]->func_ov013_02106bc0(3);
                } else {
                    mUnk_04[b]->func_ov013_02106b24(h, e, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                }
            }
            break;
        case 5:
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(4);
            break;
        case 6:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                if (v.x != -0x700) {
                    mUnk_04[b]->func_ov013_02106b24(-0x700, -0x400, 64);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            } else {
                if (v.x != 0x700) {
                    mUnk_04[b]->func_ov013_02106b24(0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            }
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(5);
            break;
        case 7:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                if (v.x != -0x700) {
                    mUnk_04[b]->func_ov013_02106b24(-0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            } else {
                if (v.x != 0x700) {
                    mUnk_04[b]->func_ov013_02106b24(0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            }
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(6);
            break;
        case 8:
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(7);
            break;
        case 9:
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(8);
            break;
        case 10:
            func_ov013_02106340_inline(&v, mUnk_04[b]->vfunc_08());
            if (v.x < 0) {
                h = -0x1000;
            } else {
                h = 0x1000;
            }
            if (v.y < 0) {
                e = -0xc00;
            } else {
                e = 0xc00;
            }
            mUnk_04[b]->func_ov013_02106b24(h, e, 128);
            mUnk_04[b]->func_ov013_02106bc0(1);
            break;
    }
}

s32 UnkStruct_02106a30::func_ov013_02106228(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 r;
    u32 s;
    if (c == g || d == h) {
        return 1;
    }
    if (a >= c) {
        if (a < e && a < g || c > e && c > g) {
            return 0;
        }
    } else {
        if (c < e && c < g || a > e && a > g) {
            return 0;
        }
    }
    if (b >= d) {
        if (b < f && b < h || d > f && d > h) {
            return 0;
        }
    } else {
        if (d < f && d < h || b > f && b > h) {
            return 0;
        }
    }
    i = b - d;
    j = a - c;
    k = j;
    k *= h - b;
    l = i;
    l *= a - g;
    if (k + l < 0) {
        m = 1;
    } else {
        m = 0;
    }
    j *= f - b;
    i *= a - e;
    r = j + i;
    if (r * m != 0) {
        return 1;
    }
    {
        s32 n = f - h;
        s32 o = e - g;
        s32 p = o * (d - f) + n * (e - c);
        s32 q;
        if (p < 0) {
            q = 1;
        } else {
            q = 0;
        }
        s = o * (b - f) + n * (e - a);
        if (s * q != 0) {
            return 1;
        }
        return 0;
    }
}

static inline u32 func_ov013_02106090_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

CommuMachineCtrl::CommuMachine::CommuMachine(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    mUnk_2b0 = 0;
    mUnk_2bc = 0;
    mUnk_2c0 = 0;
    mUnk_2c4 = 0;
    mUnk_2c5 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a == 0) {
        func_020b45b8(&f, "mainmenu/DLmachine.dat");
        mUnk_2b0 = func_020b20e8(func_ov013_02106090_inline(&f, 1));
        func_020b44a0(&f, mUnk_2b0, 0);
        DC_FlushRange(mUnk_2b0, func_020b4554(&f));
        func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
        for (i = 0; i < 2; i++) {
            mUnk_2b4[i] = (Unk02007048B *) func_020b4fb0(&u, data_ov013_02107074[i]);
        }
    } else {
        func_020b45b8(&f, "mainmenu/DLmachine_hyouji.dat");
        mUnk_2b0 = func_020b20e8(func_ov013_02106090_inline(&f, 1));
        func_020b44a0(&f, mUnk_2b0, 0);
        DC_FlushRange(mUnk_2b0, func_020b4554(&f));
        func_020b5148(&u, mUnk_2b0, func_020b4554(&f));
        for (i = 0; i < 2; i++) {
            mUnk_2b4[i] = (Unk02007048B *) func_020b4fb0(&u, data_ov013_0210706c[i]);
        }
    }
    *(u32 *) func_02006fb8((Unk02006fb8 *) this) |= 0x20;
    func_ov013_02105f08(mUnk_2c4);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

CommuMachineCtrl::CommuMachine::~CommuMachine() {
    if (mUnk_2b0 != 0) {
        func_020b20b0(mUnk_2b0);
    }
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105f6c() {
    if (mUnk_2c5 != 0) {
        Vec3 v = *vfunc_08();
        if (v.y != mUnk_2bc) {
            if (mUnk_2c0 != 0xc0) {
                mUnk_2c0 += 16;
                if (mUnk_2c0 > 0xc0) {
                    mUnk_2c0 = 0xc0;
                }
            }
            if (v.y > mUnk_2bc) {
                v.y -= mUnk_2c0;
                if (v.y <= mUnk_2bc) {
                    v.y = mUnk_2bc;
                    mUnk_2c5 = 0;
                }
            } else if (v.y < mUnk_2bc) {
                v.y += mUnk_2c0;
                if (v.y >= mUnk_2bc) {
                    v.y = mUnk_2bc;
                    mUnk_2c5 = 0;
                }
            }
        }
        func_0200702c(this, &v);
    }
    func_01ff8b04(this);
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105f34() {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    vfunc_0c();
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105f08(s8 a) {
    mUnk_2c4 = a;
    func_02007048(this);
    func_020070c8(this, mUnk_2b4[a]);
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105ef4(s32 a) {
    mUnk_2bc = a;
    mUnk_2c5 = 1;
}

UnkStruct_02105e88::UnkStruct_02105e88() : mUnk_00(1), mUnk_2c8(0) {
    Vec3 v;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    v.x = 0;
    v.y = 0xc00;
    v.z = 0x400;
    func_0200702c(&mUnk_00, &v);
    mUnk_00.mUnk_2a0.mUnk_0f |= 1;
    func_0200702c(&mUnk_2c8, &v);
    mUnk_2c8.mUnk_2a0.mUnk_0f |= 1;
}

void UnkStruct_02105e88::func_ov013_02105e70() {
    mUnk_00.func_ov013_02105f6c();
    mUnk_2c8.func_ov013_02105f6c();
}

void UnkStruct_02105e88::func_ov013_02105e58() {
    mUnk_00.func_ov013_02105f34();
    mUnk_2c8.func_ov013_02105f34();
}

void UnkStruct_02105e88::func_ov013_02105e08(s32 a) {
    if (a == 0) {
        mUnk_00.func_ov013_02105ef4(0xfffffc00);
        mUnk_2c8.func_ov013_02105ef4(0xfffffc00);
    } else {
        Vec3 v;
        v.z = 0;
        v.y = 0;
        v.x = 0;
        v.x = 0;
        v.y = 0xfffffc00;
        v.z = 0x400;
        func_0200702c(&mUnk_00, &v);
        func_0200702c(&mUnk_2c8, &v);
    }
}

void UnkStruct_02105e88::func_ov013_02105de4(s32 a) {
    mUnk_2c8.mUnk_2a0.mUnk_0f &= ~1;
    mUnk_2c8.func_ov013_02105f08(a);
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105d88(s32 a, s32 b) {
    mUnk_2a0.mUnk_0f &= ~1;
    if (a == 1) {
        func_020021e8(&mUnk_2a0, (u32) mUnk_30, 0);
        func_ov013_02105f08(a);
        return;
    }
    if (a != mUnk_2c4) {
        func_ov013_02105f08(a);
    }
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, b);
}

CommuEggCtrl::CommuEgg::CommuEgg(u8 a) : mUnk_2b0(0), mUnk_2b4(0), mUnk_2b8(0) {
    mUnk_2cc = 0;
    mUnk_2d0 = 0;
    mUnk_2d4 = 0x1000;
    mUnk_2d8 = 0x1000;
    mUnk_2dc = 0x1000;
    mUnk_2e0 = 0x1000;
    mUnk_2e4 = 0;
    mUnk_2e8 = 0;
    mUnk_2ec = 0;
    mUnk_2f0 = 0;
    mUnk_2f4 = 0;
    mUnk_2f8 = 0;
    mUnk_2fc = 0;
    mUnk_300 = 0;
    mUnk_302 = 0;
    mUnk_304 = a;
    mUnk_305 = 0;
    *(u32 *) func_02006fb8((Unk02006fb8 *) this) |= 0x20;
}

void CommuEggCtrl::CommuEgg::func_ov013_02105b1c() {
    func_ov013_02105858();
    func_01ff8b04(this);
    if (mUnk_305 != 0) {
        Vec3 v = *vfunc_08();
        if (v.y != mUnk_2cc) {
            if (v.y > mUnk_2cc) {
                v.y -= mUnk_2d0;
                if (v.y <= mUnk_2cc) {
                    v.y = mUnk_2cc;
                    mUnk_305 = 0;
                }
            } else if (v.y < mUnk_2cc) {
                v.y += mUnk_2d0;
                if (v.y >= mUnk_2cc) {
                    v.y = mUnk_2cc;
                    mUnk_305 = 0;
                }
            }
        }
        func_0200702c(this, &v);
    }
    if (mUnk_2e4 != 0) {
        s32 q = (mUnk_2e0 - mUnk_2d8) / mUnk_2e4;
        mUnk_2d4 += (mUnk_2dc - mUnk_2d4) / mUnk_2e4;
        mUnk_2d8 += q;
        mUnk_2e4--;
        s32 t = mUnk_2d8;
        mUnk_70 = mUnk_2d4;
        mUnk_74 = t;
        mUnk_78 = 0x1000;
    }
    if (mUnk_2f0 != 0) {
        mUnk_2e8 += (mUnk_2ec - mUnk_2e8) / mUnk_2f0;
        mUnk_2f0--;
    }
    if (mUnk_2fc != 0) {
        mUnk_2f4 += (mUnk_2f8 - mUnk_2f4) / mUnk_2fc;
        mUnk_2fc--;
        mUnk_80 = mUnk_2f4;
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_02105adc() {
    s32 a = mUnk_2e8 >> 12;
    if (a != 0) {
        func_020071f8(this, 0, 0, 3, 21, a, 0);
        func_02007484(this, vfunc_08()->z, 3);
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_02105aac(Unk02007048B *a) {
    func_02007048(this);
    func_020070c8(this, a);
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, mUnk_304);
}

void CommuEggCtrl::CommuEgg::func_ov013_02105a88(s32 a) {
    mUnk_2cc = a;
    mUnk_2d0 = 0x140;
    mUnk_305 = 1;
}

void CommuEggCtrl::CommuEgg::func_ov013_02105a68(s32 a, s32 b) {
    s32 c = a << 12;
    mUnk_2ec = c;
    mUnk_2f0 = b;
    if (b == 0) {
        mUnk_2e8 = c;
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_02105a24(s32 a, s32 b, s32 c) {
    mUnk_2dc = a;
    mUnk_2e0 = b;
    mUnk_2e4 = c;
    if (c == 0) {
        mUnk_2d4 = a;
        mUnk_2d8 = b;
        s32 d = mUnk_2d8;
        mUnk_70 = mUnk_2d4;
        mUnk_74 = d;
        mUnk_78 = 0x1000;
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_021059fc(s32 a, s32 b) {
    mUnk_2f8 = a;
    mUnk_2fc = b;
    if (b == 0) {
        mUnk_2f4 = a;
        mUnk_80 = mUnk_2f4;
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_021059c8(s32 a) {
    if (a == -1) {
        mUnk_2b0 = 0;
    } else {
        mUnk_2b0 = data_ov013_02107260[a];
    }
    mUnk_300 = 0;
    mUnk_302 = 0;
}

static inline u32 func_ov013_02105784_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_ov013_02105784_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void CommuEggCtrl::CommuEgg::func_ov013_02105858() {
    Unk0206a318C t;
    if (mUnk_2b0 == 0) {
        return;
    }
    if (mUnk_302 != 0) {
        mUnk_302 = mUnk_302 - 1;
    }
    if (mUnk_302 == 0) {
        while (mUnk_302 == 0) {
            s32 i = mUnk_300;
            Unk0210570cB *r = &mUnk_2b0[i];
            switch (mUnk_2b0[i].mUnk_00) {
                case 0:
                    mUnk_300++;
                    mUnk_302 = mUnk_2b0[(u32) i].mUnk_02;
                    break;
                case 1:
                    func_ov013_02105a24(r->mUnk_04, r->mUnk_08, r->mUnk_02);
                    mUnk_300++;
                    break;
                case 2:
                    if (mUnk_304 == 0) {
                        func_ov013_02105a68(r->mUnk_04, r->mUnk_02);
                    } else if (mUnk_304 == 1) {
                        func_ov013_02105a68(r->mUnk_08, r->mUnk_02);
                    }
                    mUnk_300++;
                    break;
                case 3:
                    func_ov013_021059fc(r->mUnk_04, r->mUnk_02);
                    mUnk_300++;
                    break;
                case 4:
                    if (mUnk_304 == r->mUnk_04) {
                        func_0206f048(&t, func_0206a390(data_ov013_021083e4, r->mUnk_08, 0, 0, 0, 0, 0xffff, 0, 0, 6));
                        OFFSET_PTR(Unk0206a318C, this, 0x2b4)->mUnk_00 = t.mUnk_00;
                        OFFSET_PTR(Unk0206a318C, this, 0x2b4)->mUnk_04 = t.mUnk_04;
                    }
                    mUnk_300++;
                    break;
                case 5:
                    if (mUnk_304 == r->mUnk_04) {
                        mUnk_2bc.func_v2(r->mUnk_08);
                    }
                    mUnk_300++;
                    break;
                case 6:
                    mUnk_300 = 0;
                    break;
                case 7:
                    func_ov013_021059c8(r->mUnk_04);
                    break;
                case 8:
                    mUnk_2b0 = 0;
                    mUnk_302 = -1;
                    break;
            }
        }
    }
}

UnkStruct_02105784::UnkStruct_02105784() {
    Unk020b4f84 u;
    FSFile f;
    u8 i;
    s32 j;
    mUnk_00 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/tamago.dat");
    mUnk_00 = func_020b20e8(func_ov013_02105784_inline(&f, 1));
    func_020b44a0(&f, mUnk_00, 0);
    DC_FlushRange(mUnk_00, func_020b4554(&f));
    func_020b5148(&u, mUnk_00, func_020b4554(&f));
    for (j = 0; j < 2; j++) {
        mUnk_04[j] = (Unk02007048B *) func_020b4fb0(&u, data_ov013_02107064[j]);
    }
    if (func_ov013_02105784_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
    for (i = 0; i < 2; i++) {
        mUnk_0c[i] = new CommuEggCtrl::CommuEgg(i);
        mUnk_14[i] = 0;
        mUnk_16[i] = 0;
        func_ov013_02105618(i);
    }
}

UnkStruct_02105784::~UnkStruct_02105784() {
    u8 i;
    for (i = 0; i < 2; i++) {
        if (mUnk_0c[i] != 0) {
            delete mUnk_0c[i];
        }
    }
    if (mUnk_00 != 0) {
        func_020b20b0(mUnk_00);
    }
}

void UnkStruct_02105784::func_ov013_02105680() {
    s32 i;
    s32 a = 0;
    s32 b = 0;
    s32 c = -1;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_02105b1c();
        switch (mUnk_14[i]) {
            case 1:
                if (mUnk_0c[i]->mUnk_305 == 0) {
                    func_ov013_02105500(9, i);
                }
                break;
            case 7: {
                CommuEggCtrl::CommuEgg *q = mUnk_0c[i];
                if (func_020020d4(&q->mUnk_2a0, q->mUnk_30) != 0) {
                    func_ov013_02105500(a, i);
                }
                break;
            }
            case 8:
                if (mUnk_0c[i]->mUnk_305 == 0) {
                    func_ov013_02105500(b, i);
                    func_ov013_021054e4(c);
                }
                break;
        }
    }
}

void UnkStruct_02105784::func_ov013_02105664() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_02105adc();
    }
}

void UnkStruct_02105784::func_ov013_02105618(s32 a) {
    Vec3 v;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    if (a == 0) {
        v.x = -128;
        v.y = 0x1200;
        v.z = 0x200;
    } else {
        v.x = -128;
        v.y = 0x1200;
        v.z = 0x400;
    }
    func_0200702c(mUnk_0c[a], &v);
}

void UnkStruct_02105784::func_ov013_021055fc(s32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_ov013_02105500(b, i);
    }
}

void UnkStruct_02105784::func_ov013_02105500(s32 a, s32 b) {
    mUnk_16[b] = mUnk_14[b];
    mUnk_14[b] = a;
    switch (mUnk_14[b]) {
        case 0:
            func_ov013_02105618(b);
            mUnk_0c[b]->func_ov013_02105aac(mUnk_04[0]);
            mUnk_0c[b]->mUnk_305 = 0;
            break;
        case 1:
            func_ov013_02105618(b);
            mUnk_0c[b]->func_ov013_02105a88(0x200);
            mUnk_0c[b]->func_ov013_02105aac(mUnk_04[0]);
            mUnk_0c[b]->func_ov013_021059c8(0);
            break;
        case 2:
            mUnk_0c[b]->func_ov013_021059c8(0);
            break;
        case 3:
            mUnk_0c[b]->func_ov013_021059c8(1);
            break;
        case 4:
            mUnk_0c[b]->func_ov013_021059c8(2);
            break;
        case 5:
            mUnk_0c[b]->func_ov013_021059c8(3);
            break;
        case 6:
            mUnk_0c[b]->func_ov013_021059c8(4);
            break;
        case 7:
            if (b == 0) {
                mUnk_0c[b]->func_ov013_02105aac(mUnk_04[1]);
            }
            mUnk_0c[b]->func_ov013_021059c8(5);
            break;
        case 8:
            mUnk_0c[b]->func_ov013_02105a88(-0xe00);
            break;
        case 9:
            break;
    }
}

void UnkStruct_02105784::func_ov013_021054e4(s32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_021059c8(a);
    }
}

void CommuScrollBarCtrl::CommuArrowObj::vfunc_08() {
    UnkStruct_0206fe3c::vfunc_08();
    if (mUnk_70 != 0) {
        mUnk_70 -= 1;
        if (mUnk_70 == 0) {
            func_0208fdcc(this, 1);
        }
    }
}

void CommuScrollBarCtrl::CommuArrowObj::func_ov013_021054b0() {
    mUnk_70 = 10;
    func_0208fdcc(this, 0);
}

CommuScrollBarCtrl::CommuScrollBarCtrl(s32 a) : UnkStruct_020eb828(a) {
    s32 i;
    mUnk_1c = 0;
    for (i = 0; i < 4; i++) {
        mUnk_20[i] = 0;
    }
}

CommuScrollBarCtrl::~CommuScrollBarCtrl() {
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (mUnk_20[i] != 0) {
            delete mUnk_20[i];
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

static inline u32 func_ov013_02104e70_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_ov013_02104e70_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void CommuScrollBarCtrl::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            mUnk_15 = func_0208db44(this, b, 42, 115);
            if (mUnk_14 != 0) {
                if ((u32) b < 50) {
                    func_02029f10(mUnk_20[0], 240, 50);
                } else if ((u32) b > 123) {
                    func_02029f10(mUnk_20[0], 240, 123);
                } else {
                    func_02029f10(mUnk_20[0], 240, b);
                }
            }
            break;
        case 1:
            mUnk_20[1]->func_ov013_021054b0();
            break;
        case 2:
            mUnk_20[2]->func_ov013_021054b0();
            break;
    }
}

void CommuScrollBarCtrl::func_v0() {
    Unk020b4f84 c;
    FSFile d;
    CommuScrollBarCtrl::CommuArrowObj *p;
    u8 *r;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, "mainmenu/icon_rnet_obj.dat");
    if (mUnk_1c == 0) {
        mUnk_1c = func_020b20e8(func_ov013_02104e70_inline(&d, 1));
    }
    func_020b44a0(&d, mUnk_1c, 0);
    DC_FlushRange(mUnk_1c, func_020b4554(&d));
    func_020b5148(&c, mUnk_1c, func_020b4554(&d));
    r = func_020b4f84(&c, 0);
    if (mUnk_20[0] == 0) {
        p = new CommuArrowObj(0);
        mUnk_20[0] = p;
        func_0202a088(mUnk_20[0], (s32) r, 2, 1);
        func_02029f10(mUnk_20[0], 240, 50);
        func_0208db1c(mUnk_20[0], 1);
        func_0208fdb4(mUnk_20[0], 1, -12, -8, 6, 8);
        mUnk_20[0]->mUnk_69 = 1;
        func_0208fdcc(mUnk_20[0], 1);
        func_02029ee4(mUnk_20[0], 2);
    }
    if (mUnk_20[1] == 0) {
        p = new CommuArrowObj(*mUnk_20[0]);
        mUnk_20[1] = p;
        func_0208db1c(mUnk_20[1], 3);
        func_02029f10(mUnk_20[1], 240, 36);
        func_0208fdb4(mUnk_20[1], 1, -12, -8, 6, 8);
    }
    if (mUnk_20[2] == 0) {
        p = new CommuArrowObj(*mUnk_20[0]);
        mUnk_20[2] = p;
        func_0208db1c(mUnk_20[2], 4);
        func_02029f10(mUnk_20[2], 240, 138);
        func_0208fdb4(mUnk_20[2], 1, -12, -8, 6, 8);
    }
    if (mUnk_20[3] == 0) {
        p = new CommuArrowObj(*mUnk_20[0]);
        mUnk_20[3] = p;
        func_0208db1c(mUnk_20[3], 0);
        func_02029f10(mUnk_20[3], 231, 29);
        func_0208fdb4(mUnk_20[3], 2, 227, 42, 243, 131);
        func_02029ee4(mUnk_20[3], 3);
    }
    if (func_ov013_02104e70_inline2(&d) != 0) {
        FS_CloseFile(&d);
    }
}

void CommuScrollBarCtrl::func_v1(s32 a) {
    func_0208fdcc(mUnk_20[0], a);
    if (a == 1) {
        func_0208fdcc(mUnk_20[1], a);
        func_0208fdcc(mUnk_20[2], a);
    }
    func_0208fdcc(mUnk_20[3], a);
    mUnk_19 = a == 0 ? 1 : 0;
}

void CommuScrollBarCtrl::func_v3() {
    func_02029f10(mUnk_20[0], 240, mUnk_15 * 73 / mUnk_14 + 50);
}

s32 CommuScrollBarCtrl::func_v4(s32 a, s32 b) {
    s32 i;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
        if (func_0208fd3c(mUnk_20[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (func_0208fd3c(mUnk_20[i], a, b) != 0) {
                mUnk_1a = 1;
                return i;
            }
        }
        mUnk_1a = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1a = 0;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x40) != 0) {
        return 1;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x80) != 0) {
        return 2;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x20) != 0) {
        return 3;
    }
    if ((func_02001aec(&data_020f1878->mUnk_1c) & 0x10) != 0) {
        return 4;
    }
    return -1;
}

s32 CommuScrollBarCtrl::func_v5(u32 a, u32 b) {
    if ((mUnk_1b == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (func_02001aec(&data_020f1878->mUnk_1c) & 0x4000) != 0)) {
        if (func_0208fd3c(mUnk_20[3], a, b) != 0) {
            mUnk_1b = 1;
            return func_0208db44(this, b, 42, 115);
        }
        mUnk_1b = 0;
    }
    if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

UnkStruct_021048b0::UnkStruct_021048b0(u8 a) {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = a;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/charmake_cursor.dat");
    mUnk_20 = func_020b20e8(func_ov013_02104e70_inline(&f, 1));
    func_020b44a0(&f, mUnk_20, 0);
    DC_FlushRange(mUnk_20, func_020b4554(&f));
    func_020b5148(&u, mUnk_20, func_020b4554(&f));
    q = func_020b4fb0(&u, data_ov013_0210711c);
    mUnk_10 = new CommuSetString::CommuCursor((Unk02007048B *) q);
    func_020b45b8(&f, "mainmenu/password_cursor.dat");
    mUnk_24 = func_020b20e8(func_ov013_02104e70_inline(&f, 1));
    func_020b44a0(&f, mUnk_24, 0);
    DC_FlushRange(mUnk_24, func_020b4554(&f));
    func_020b5148(&u, mUnk_24, func_020b4554(&f));
    q = func_020b4fb0(&u, data_ov013_0210711c);
    mUnk_14 = new CommuSetString::CommuCursorSub(q);
    mUnk_18 = new CommuSetString::CommuCursorSub(q);
    func_02029ee4(mUnk_18, 1);
    mUnk_1c = new CommuSetString::CommuCursorSub(q);
    func_ov013_02104df8();
    mUnk_2a = 0;
    if (func_ov013_02104e70_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_021048b0::~UnkStruct_021048b0() {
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
        delete mUnk_1c;
    }
    if (mUnk_20 != 0) {
        func_020b20b0(mUnk_20);
    }
    if (mUnk_24 != 0) {
        func_020b20b0(mUnk_24);
    }
}

void UnkStruct_021048b0::func_ov013_02104df8() {
    mUnk_29 = 0;
    mUnk_2b = 0;
    mUnk_2c = 0;
}

static inline Unk020519ccH *func_ov013_02104588_inline(void *p) {
    return new (p) Unk020519ccH(0x2e, 14, 0x19000, 0);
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

CommuSetString::CommuCursor::CommuCursor(Unk02007048B *a) {
    mUnk_2b0 = 0;
    mUnk_2b2 = 0;
    mUnk_2b4 = 0;
    mUnk_2b6 = 0;
    mUnk_2b8 = 15;
    func_020070c8(this, a);
    func_020021e8(&mUnk_2a0, (u32) mUnk_30, 0);
    mUnk_84 |= 1;
}

CommuSetString::CommuCursor::~CommuCursor() {}

void CommuSetString::CommuCursor::func_ov013_021049ec(s32 a) {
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

void CommuSetString::CommuCursor::func_ov013_021049b0() {
    if (mUnk_2b8 != 0) {
        func_020071f8(this, 0, 0, 3, 21, mUnk_2b8, 0);
        func_02007484(this, vfunc_08()->z, 3);
    }
}

void CommuSetString::CommuCursor::func_ov013_02104918(u8 a, s32 b, s32 c, s32 d, s8 e) {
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

CommuSetString::CommuCursorSub::CommuCursorSub(u8 *a) : Obj(32) {
    func_0202a088(this, (s32) a, 0, 1);
    func_0202a148(this, 0);
    func_02029f5c(this, 1);
}

CommuSetString::CommuCursorSub::~CommuCursorSub() {}

void func_ov013_02104890(Obj *a, s8 b, s32 c, s32 d) {
    func_0202a148(a, b);
    func_02029f5c(a, 0);
    func_02029f10(a, c, d);
}

void func_ov013_02104878() {
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}

ModeCommuInit::ModeCommuInit() {
    Unk020519ccH *p;
    FS_LoadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    DC_FlushAll();
    IC_InvalidateAll();
    func_0201ef40(&(ModeBank &) *this);
    func_0201f0b4(&(ModeBank &) *this, 3);
    func_0201f074(&(ModeBank &) *this, 4);
    func_0201f114(&(ModeBank &) *this, 8);
    func_0201f094(&(ModeBank &) *this, 0x10);
    func_0201f0f4(&(ModeBank &) *this, 0x60);
    func_0201f054(&(ModeBank &) *this, 0x100);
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
    p = func_ov013_02104588_inline(::operator new(0x2c));
    data_ov013_021083e4 = p;
    func_020648bc(p->mUnk_0024.mUnk_04, "ef/koori_pika_m.dat");
}

static inline void func_ov013_02103cf8_inline(Vec3 *a, Vec3 *b) {
    Vec3 c;
    c.x = b->x;
    c.y = b->y;
    c.z = b->z;
    func_020b144c(a, &c);
}

static inline u32 func_ov013_02103cf8_inline2(s32 n) {
    return func_ov015_02108424() * n;
}

ModeCommu::ModeCommu()
    : mUnk_627c(0), mUnk_b400(0), mUnk_b404(0), mUnk_b408(0), mUnk_b40c(0), mUnk_b410(0), mUnk_b414(0), mUnk_b418(0),
      mUnk_b41c(0), mUnk_b444(0), mUnk_b46c(0), mUnk_b494(0), mUnk_b4bc(0), mUnk_b4e4(0), mUnk_b50c(0), mUnk_b534(0),
      mUnk_b538(0), mUnk_b53c(0), mUnk_b540(0, 2), mUnk_b5b0(0), mUnk_b5b4(0), mUnk_b5b8(0), mUnk_b5bc(0), mUnk_b5c0(0),
      mUnk_b5c4(0), mUnk_b5c8(0), mUnk_b5cc(0), mUnk_b5d0(0), mUnk_b5d4(0), mUnk_b5f8(0), mUnk_b5fc(0), mUnk_b600(0),
      mUnk_b618(0), mUnk_b61c(0), mUnk_b620(0), mUnk_b624(0), mUnk_b628(0), mUnk_b62c(0), mUnk_b630(0), mUnk_b634(0),
      mUnk_b638(0), mUnk_b63c(0), mUnk_b640(0), mUnk_b644(0), mUnk_b648(4) {
    u8 m[6];
    u32 s;
    s32 i;
    mUnk_bc30 = 0;
    mUnk_bc34 = 0;
    mUnk_bc38 = 0;
    mUnk_bc3c = 0;
    mUnk_bc40 = 0;
    mUnk_bc44 = 0;
    mUnk_bc48 = 0;
    mUnk_bc4c = 0;
    mUnk_bc50 = 0;
    mUnk_bc54 = 0;
    mUnk_bc58 = 0;
    mUnk_bc5c = 0;
    mUnk_bc60 = 0;
    mUnk_bc64 = 0;
    mUnk_bd30 = 0;
    mUnk_bd54 = 0;
    mUnk_bd58 = 0;
    mUnk_bd5c = -1;
    mUnk_bd60 = 0;
    mUnk_bd62 = 0;
    mUnk_bd64 = 0;
    mUnk_bd66 = 0;
    mUnk_bd68 = 0;
    mUnk_bd69 = 0;
    mUnk_bd6a = -1;
    mUnk_bd6b = 0;
    mUnk_bd6c = 0;
    mUnk_bd6d = 0;
    mUnk_bd6e = 0;
    mUnk_bd6f = 0;
    mUnk_bd70 = 0;
    mUnk_bd74 = -1;
    mUnk_bd78 = 0;
    mUnk_bd7c = 0;
    mUnk_bd7d = 0;
    mUnk_bd80 = -1;
    mUnk_bd84 = 0xffff0000;
    mUnk_bd88 = 0xffff0000;
    mUnk_bd8c = 0;
    mUnk_bd90 = 0;
    mUnk_bd94 = 0;
    mUnk_bd98 = 0;
    mUnk_bd9c = 0;
    mUnk_bda0 = 0;
    mUnk_bda1 = 0;
    mUnk_bda2 = func_0201530c(data_020f18ac);
    s = OS_GetTickLo();
    OS_GetMacAddress(m);
    s *= m[3] * (m[2] * (m[0] * m[1]));
    mUnk_bc30 = new Unk020b2bfc(s | 1);
    for (i = 0; i < reg_GX_VCOUNT; i++) {
        func_020b2bfc(mUnk_bc30);
    }
    Vec4 t = {0xc00, -0xc00, -0x1000, 0x1000};
    mUnk_00ac.mUnk_40 = 2;
    mUnk_00ac.mUnk_30 = t.x;
    mUnk_00ac.mUnk_34 = t.y;
    mUnk_00ac.mUnk_38 = t.z;
    mUnk_00ac.mUnk_3c = t.wComponent;
    Vec3 v;
    func_020b1468(&v, 0, 0, 0x1000);
    func_020b49e0(&mUnk_00ac, &v);
    Vec3 w;
    func_020b1468(&w, 0, 0, 0);
    func_ov013_02103cf8_inline(&mUnk_00ac.mUnk_10, &w);
    Vec4 u = {0x10f81, 0, 0, 0x20000};
    mUnk_010c.mUnk_40 = 2;
    mUnk_010c.mUnk_30 = u.x;
    mUnk_010c.mUnk_34 = u.y;
    mUnk_010c.mUnk_38 = u.z;
    mUnk_010c.mUnk_3c = u.wComponent;
    Vec3 y;
    y.x = 0xffff0000;
    y.y = 0;
    y.z = 0xc000;
    Vec3 z = y;
    z.y += 0x40000;
    z.z += 0x40000;
    func_020b49e0(&mUnk_010c, &z);
    func_ov013_02103cf8_inline(&mUnk_010c.mUnk_10, &y);
    for (i = 0; i < 3; i++) {
        mUnk_b5d8[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mUnk_b5e4[i] = 0;
        mUnk_b604[i] = 0;
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1c00;
    if (mUnk_b400 == 0) {
        mUnk_b400 = func_020b20e8(0x3000);
    }
    if (mUnk_b408 == 0) {
        mUnk_b408 = func_020b20e8(0x4000);
    }
    if (mUnk_b40c == 0) {
        mUnk_b40c = func_020b20e8(0x4800);
    }
    if (mUnk_b410 == 0) {
        mUnk_b410 = func_020b20e8(0x3c00);
    }
    func_ov013_02102fd0(0x00d50004);
    func_ov013_02102e28(data_ov013_02108050);
    func_ov013_021029d0();
    func_ov013_02102af8();
    func_ov013_02102570();
    mUnk_bd64 = 0x100;
    reg_G2_BG1OFS = (mUnk_bd64 << 16) & 0x01ff0000;
    mUnk_bd66 = 0x100;
    reg_G2S_DB_BG0OFS = mUnk_bd66 & 0x1ff;
    reg_G2S_DB_BG1OFS = mUnk_bd66 & 0x1ff;
    mUnk_bc4c = func_0209ae50();
    if (mUnk_bc4c != 0) {
        mUnk_bc48 = (u8 *) func_020b20e8(mUnk_bc4c);
        mUnk_bd6c = 5;
        mUnk_bd6d = 5;
    } else {
        mUnk_bc54 = func_020b20e8(func_ov015_02109360());
        mUnk_bc58 = ::operator new(0x30);
        mUnk_bc5c = ::operator new(0x30);
        mUnk_bc44 = func_020b20e8(func_ov013_02103cf8_inline2(1));
        mUnk_bc48 = (u8 *) func_020b20e8(0xf000);
        if (func_02015270(data_020f18ac) != 0) {
            mUnk_bd90 = func_ov013_020fa61c();
            if (mUnk_bd90 < 22) {
                if (func_020b2bd4(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 0;
                } else {
                    mUnk_bd94 = 1;
                }
            } else if (func_020b2bd4(mUnk_bc30, 16) == 0) {
                mUnk_bd94 = 8;
            } else if (mUnk_bd90 < 43) {
                if (func_020b2bd4(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 2;
                } else {
                    mUnk_bd94 = 3;
                }
            } else if (mUnk_bd90 < 64) {
                if (func_020b2bd4(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 3;
                } else {
                    mUnk_bd94 = 4;
                }
            } else if (mUnk_bd90 < 83) {
                if (func_020b2bd4(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 4;
                } else {
                    mUnk_bd94 = 5;
                }
            } else {
                if (func_020b2bd4(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 6;
                } else {
                    mUnk_bd94 = 7;
                }
            }
        }
        for (i = 0; i < 7; i++) {
            if (func_02015550(data_020f18ac, i + 0x1039) != 0) {
                mUnk_bda1 = 1;
                break;
            }
        }
    }
    func_ov013_020fa420(0x001d101a, 0);
    func_020202dc(this, 0x3c);
    func_02020294(this, 0x3c);
    data_ov013_021083e0 = this;
}

static inline u32 func_ov013_02102fd0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

ModeCommu::~ModeCommu() {
    CursorObjBase *p;
    Obj *q;
    Unk020519ccH *r;
    s32 i;
    if (func_02098a3c(data_020f4754, mUnk_627c) != 0) {
        delete mUnk_627c;
    }
    func_ov013_02101b18();
    func_ov013_02101adc();
    func_ov013_02101a98();
    func_ov013_02101a54();
    func_ov013_02101a1c();
    func_ov013_021019e4();
    if (mUnk_bd98 != 0) {
        ::operator delete(mUnk_bd98);
    }
    if (mUnk_bc48 != 0) {
        func_020b20b0(mUnk_bc48);
    }
    if (mUnk_bc44 != 0) {
        func_020b20b0(mUnk_bc44);
    }
    if (mUnk_bc54 != 0) {
        func_020b20b0(mUnk_bc54);
    }
    if (mUnk_bc58 != 0) {
        ::operator delete(mUnk_bc58);
    }
    if (mUnk_bc5c != 0) {
        ::operator delete(mUnk_bc5c);
    }
    if (mUnk_bd30 != 0) {
        func_020b20b0(mUnk_bd30);
    }
    if (mUnk_bd58 != 0) {
        func_020b20b0(mUnk_bd58);
    }
    p = mUnk_b600;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
    }
    q = mUnk_b61c;
    if (q != 0) {
        delete q;
    }
    q = mUnk_b618;
    if (q != 0) {
        delete q;
    }
    q = mUnk_b620;
    if (q != 0) {
        delete q;
    }
    q = mUnk_b62c;
    if (q != 0) {
        delete q;
    }
    for (i = 0; i < 5; i++) {
        q = mUnk_b604[i];
        if (q != 0) {
            delete q;
        }
    }
    if (mUnk_b5b0 != 0) {
        delete mUnk_b5b0;
    }
    if (mUnk_b538 != 0) {
        func_020b20b0(mUnk_b538);
    }
    if (mUnk_b53c != 0) {
        func_020b20b0(mUnk_b53c);
    }
    if (mUnk_b5cc != 0) {
        func_020b20b0(mUnk_b5cc);
    }
    if (mUnk_b5c8 != 0) {
        func_020b20b0(mUnk_b5c8);
    }
    if (mUnk_b5bc != 0) {
        func_020b20b0(mUnk_b5bc);
    }
    if (mUnk_b5b8 != 0) {
        func_020b20b0(mUnk_b5b8);
    }
    if (mUnk_b5b4 != 0) {
        func_020b20b0(mUnk_b5b4);
    }
    if (mUnk_b400 != 0) {
        func_020b20b0(mUnk_b400);
    }
    if (mUnk_b404 != 0) {
        func_020b20b0(mUnk_b404);
    }
    if (mUnk_b408 != 0) {
        func_020b20b0(mUnk_b408);
    }
    if (mUnk_b40c != 0) {
        func_020b20b0(mUnk_b40c);
    }
    if (mUnk_b410 != 0) {
        func_020b20b0(mUnk_b410);
    }
    if (mUnk_b414 != 0) {
        func_020b20b0(mUnk_b414);
    }
    if (mUnk_b418 != 0) {
        func_020b20b0(mUnk_b418);
    }
    if (mUnk_bc30 != 0) {
        delete mUnk_bc30;
    }
    r = data_ov013_021083e4;
    if (r != 0) {
        delete r;
        data_ov013_021083e4 = 0;
    }
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
    reg_G2_BLDCNT = 0;
    reg_G2S_DB_BLDCNT = 0;
    func_020644b8(func_02064494());
    func_020b1074(1, 0);
    data_020f18c8->mUnk_14605 = 1;
    data_020f18c8->mUnk_14604 = 1;
    DC_FlushAll();
    IC_InvalidateAll();
    FS_UnloadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
}

UnkStruct_0201e8d0B *ModeCommu::func_v118() {
    UnkStruct_0201e8d0B *r = 0;
    u16 c;
    u16 b;
    func_0206c054(data_ov013_021083e4);
    func_0206c018(data_ov013_021083e4);
    c = data_020f1878->mUnk_1c.mUnk_04;
    b = data_020f1878->mUnk_1c.mUnk_02;
    mUnk_b678.func_ov013_02106878(b, c);
    mUnk_b688.func_ov013_02105e70();
    func_0208ea0c(&mUnk_b540);
    func_ov013_020ff940();
    func_ov013_020ff89c();
    func_ov013_020ff848();
    if (mUnk_bc64 != 0) {
        func_ov015_02109060();
        if (func_ov015_02108c8c() != 0) {
            mUnk_bc64 = 0;
            mUnk_b618->func_ov013_02106eb8(0);
        }
    }
    if (mUnk_bd88 != 0xffff0000) {
        if (mUnk_bd84 != 0xffff0000) {
            func_v85(mUnk_bd8c);
            mUnk_bd84 = 0xffff0000;
        } else if (func_0201e4b4(&data_020f18c8->mUnk_08) == 0) {
            func_v84(mUnk_bd88, 0);
            mUnk_bd84 = mUnk_bd88;
            mUnk_bd88 = 0xffff0000;
        }
    }
    switch (mUnk_bd6c) {
        case 0:
            r = func_ov013_020ff10c(b, c);
            break;
        case 1:
            r = func_ov013_020feab8(b, c);
            break;
        case 2:
            r = func_ov013_020fe7e4(b, c);
            break;
        case 3:
            r = func_ov013_020fe45c(b, c);
            break;
        case 4:
            r = func_ov013_020fe158(b, c);
            break;
        case 5:
            r = func_ov013_020fdcec(b, c);
            break;
        case 6:
            r = func_ov013_020fdb10(b, c);
            break;
        case 7:
            r = func_ov013_020fd7b0(b, c);
            break;
        case 8:
            r = func_ov013_020fd61c(b, c);
            break;
        case 9:
            r = func_ov013_020fd4c4(b, c);
            break;
        case 10:
            r = func_ov013_020fd3dc(b, c);
            break;
        case 11:
            r = func_ov013_020fd164(b, c);
            break;
        case 12:
            r = func_ov013_020fcb10(b, c);
            break;
        case 13:
            r = func_ov013_020fc504(b, c);
            break;
        case 14:
            r = func_ov013_020fbebc(b, c);
            break;
        case 15:
            r = func_ov013_020fb840(b, c);
            break;
        case 16:
            r = func_ov013_020fb490(b, c);
            break;
        case 17:
            r = func_ov013_020fb2ac(b, c);
            break;
        case 18:
            r = func_ov013_020faff0(b, c);
            break;
    }
    mUnk_bc18.func_ov013_02105680();
    return r;
}

void ModeCommu::func_v119() {
    if (mUnk_00ac.func_v0() != 0) {
        if (mUnk_bc34 != 0) {
            mUnk_bc34->func_ov013_02104b64();
        }
        mUnk_b678.func_ov013_0210685c();
        mUnk_b688.func_ov013_02105e58();
        mUnk_bc18.func_ov013_02105664();
        mUnk_00ac.func_v1();
    }
    if (mUnk_010c.func_v0() != 0) {
        func_0206bfcc(data_ov013_021083e4, 0x7fff);
        mUnk_010c.func_v1();
    }
}

inline ModeCommuInit::~ModeCommuInit() {}

void ModeCommu::func_ov013_02102fd0(u32 b) {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/menu_rnet2.dat");
    if (mUnk_b404 == 0) {
        mUnk_b404 = func_020b20e8(func_ov013_02102fd0_inline(&f, 1));
    }
    func_020b44a0(&f, mUnk_b404, 0);
    DC_FlushRange(mUnk_b404, func_020b4554(&f));
    func_020b5148(&u, mUnk_b404, func_020b4554(&f));
    mUnk_b534 = (Unk0202ba08B *) func_020b4fb0(&u, "menu_rnet2Desc");
    mUnk_b534->mUnk_04->mUnk_04 = 0x600;
    func_0202b6f4((Unk0202ba08 *) &mUnk_b444, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_b444, mUnk_7400);
    func_0202b5c8((Unk0202ba08 *) &mUnk_b444, 2, 0x4000, 0x40, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_b444, mUnk_b534, 2, 0, 0);
    func_ov013_021004f0(func_02097f74(data_020f474c, 17, 0x00d50000));
    func_ov013_02100398(func_02097f74(data_020f474c, 17, b));
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_02102ee8(const char *a, s16 b, s32 c) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, a);
    func_020b44a0(&f, mUnk_b400, 0);
    DC_FlushRange(mUnk_b400, func_020b4554(&f));
    func_020b5148(&u, mUnk_b400, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    if (c != 0) {
        p->mUnk_04->mUnk_04 = c << 5;
    }
    func_0202b6f4((Unk0202ba08 *) &mUnk_b41c, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_b41c, mUnk_6400);
    func_0202b5c8((Unk0202ba08 *) &mUnk_b41c, 1, 0x4000, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_b41c, p, 1, 0, 0);
    mUnk_bd64 = b;
    reg_G2_BG1OFS = (mUnk_bd64 << 16) & 0x1ff0000;
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_02102e28(const char *b) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, b);
    func_020b44a0(&f, mUnk_b408, 0);
    DC_FlushRange(mUnk_b408, func_020b4554(&f));
    func_020b5148(&u, mUnk_b408, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_b46c, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_b46c, mUnk_7c00);
    func_0202b5c8((Unk0202ba08 *) &mUnk_b46c, 3, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_b46c, p, 3, 0, 0);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_02102c84(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    vu16 z;
    vu16 y;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (data_ov013_021074ac[a].mUnk_00 != 0) {
        z = 0;
        MIi_CpuClear16(z, mUnk_8400, 0x1000);
        func_020b45b8(&f, data_ov013_021074ac[a].mUnk_00);
        func_020b44a0(&f, mUnk_b40c, 0);
        DC_FlushRange(mUnk_b40c, func_020b4554(&f));
        func_020b5148(&u, mUnk_b40c, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4f84(&u, 0);
        func_0202b6f4((Unk0202ba08 *) &mUnk_b494, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_b494, mUnk_8400);
        func_0202b5c8((Unk0202ba08 *) &mUnk_b494, 4, 0x4000, 0x60, 0x800);
        func_0202b708((Unk0202ba08 *) &mUnk_b494, p, 4, 0, 0);
    }
    if (data_ov013_021074ac[a].mUnk_04 != 0) {
        y = 0;
        MIi_CpuClear16(y, mUnk_9400, 0x1000);
        func_020b45b8(&f, data_ov013_021074ac[a].mUnk_04);
        func_020b44a0(&f, mUnk_b410, 0);
        DC_FlushRange(mUnk_b410, func_020b4554(&f));
        func_020b5148(&u, mUnk_b410, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4f84(&u, 0);
        func_0202b6f4((Unk0202ba08 *) &mUnk_b4bc, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_b4bc, mUnk_9400);
        func_0202b5c8((Unk0202ba08 *) &mUnk_b4bc, 5, 0x4000, 0xa0, 0x800);
        func_0202b708((Unk0202ba08 *) &mUnk_b4bc, p, 5, 0, 0);
    }
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1f00;
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

static inline u32 func_ov013_02102570_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void ModeCommu::func_ov013_02102af8() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov013_02108050);
    if (mUnk_b414 == 0) {
        mUnk_b414 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    }
    func_020b44a0(&f, mUnk_b414, 0);
    DC_FlushRange(mUnk_b414, func_020b4554(&f));
    func_020b5148(&u, mUnk_b414, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_b4e4, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_b4e4, mUnk_a400);
    func_0202b5c8((Unk0202ba08 *) &mUnk_b4e4, 6, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_b4e4, p, 6, 0, 0);
    func_020b45b8(&f, "mainmenu/menu_rnet_up.dat");
    if (mUnk_b418 == 0) {
        mUnk_b418 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    }
    func_020b44a0(&f, mUnk_b418, 0);
    DC_FlushRange(mUnk_b418, func_020b4554(&f));
    func_020b5148(&u, mUnk_b418, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_b50c, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_b50c, mUnk_ac00);
    func_0202b5c8((Unk0202ba08 *) &mUnk_b50c, 7, 0x4400, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_b50c, p, 7, 0, 0);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_021029d0() {
    Unk020b4f84 u;
    FSFile f;
    void *p;
    Unk0202ba08B *b;
    Unk0202ba08C *c;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_b538 == 0) {
        mUnk_b538 = func_020b20e8(0xc0);
    }
    if (mUnk_b53c == 0) {
        mUnk_b53c = func_020b20e8(0xc0);
    }
    func_020b45b8(&f, data_ov013_0210734c);
    p = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&u, p, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    c = b->mUnk_08;
    MIi_CpuCopy16(c->mUnk_00, mUnk_b538, c->mUnk_04);
    func_020b20b0(p);
    func_020b45b8(&f, data_ov013_02107368);
    p = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&u, p, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    c = b->mUnk_08;
    MIi_CpuCopy16(c->mUnk_00, mUnk_b53c, c->mUnk_04);
    func_020b20b0(p);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_02102964(s32 b) {
    func_020b6674(data_020f5008, 0x67, (s32) mUnk_b538 + (b << 5),
                  (*func_0202b678((Unk0202ba08 *) &mUnk_b494))->mUnk_00, 0x20);
    func_020b6674(data_020f5008, 0x67, (s32) mUnk_b53c + ((b + 2) << 5),
                  (*func_0202b678((Unk0202ba08 *) &mUnk_b4bc))->mUnk_00 + 0x40, 0x20);
}

void ModeCommu::func_ov013_02102570() {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    Obj *q;
    CommuAntennaObj *r;
    s32 t;
    s32 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "mainmenu/icon_rnet_base1.dat");
    mUnk_b5b8 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, mUnk_b5b8, 0);
    DC_FlushRange(mUnk_b5b8, func_020b4554(&f));
    func_020b5148(&u, mUnk_b5b8, func_020b4554(&f));
    mUnk_b630 = (s32) func_020b4f84(&u, 0);
    func_020b45b8(&f, "mainmenu/icon_rnet_base2.dat");
    mUnk_b5bc = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, mUnk_b5bc, 0);
    DC_FlushRange(mUnk_b5bc, func_020b4554(&f));
    func_020b5148(&u, mUnk_b5bc, func_020b4554(&f));
    mUnk_b634 = (s32) func_020b4f84(&u, 0);
    func_020b45b8(&f, "mainmenu/icon_rnet_base3.dat");
    mUnk_b5b4 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, mUnk_b5b4, 0);
    DC_FlushRange(mUnk_b5b4, 4);
    func_020b5148(&u, mUnk_b5b4, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    p = (CursorObjBase *) ::operator new(0xa4);
    if (p != 0) {
        func_0208e698(p, 0x800);
        p->mUnk_80 = 0;
    }
    mUnk_b600 = p;
    func_0208e074(mUnk_b600, t, 0, 2, 2, 1, 1);
    func_0208e140(mUnk_b600, 210, 13);
    func_0208fdb4(mUnk_b600, 1, -40, -10, 40, 10);
    mUnk_b600->mUnk_69 = 1;
    func_0208e114(mUnk_b600, 0, 0);
    func_ov013_02101878(0x00d50015);
    mUnk_b648.func_v0();
    for (i = 0; i < 5; i++) {
        q = new Obj(*mUnk_b648.mUnk_20[0]);
        mUnk_b604[i] = q;
        func_0202a148(mUnk_b604[i], 2);
        func_02029ee4(mUnk_b604[i], 2);
        func_02029f5c(mUnk_b604[i], 1);
    }
    func_020b45b8(&f, "mainmenu/wireless_on.dat");
    mUnk_b5cc = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, mUnk_b5cc, 0);
    DC_FlushRange(mUnk_b5cc, func_020b4554(&f));
    func_020b5148(&u, mUnk_b5cc, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_b620 = new Obj(0);
    func_0202a088(mUnk_b620, t, 1, 1);
    func_0202a148(mUnk_b620, 0);
    func_02029ee4(mUnk_b620, 2);
    func_02029f5c(mUnk_b620, 1);
    func_020b45b8(&f, "mainmenu/wireless_strength.dat");
    mUnk_b5c8 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, mUnk_b5c8, 0);
    DC_FlushRange(mUnk_b5c8, func_020b4554(&f));
    func_020b5148(&u, mUnk_b5c8, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    r = new CommuAntennaObj(32);
    mUnk_b618 = r;
    func_0202a088(mUnk_b618, t, 1, 1);
    func_0202a148(mUnk_b618, 0);
    func_02029ee4(mUnk_b618, 0);
    func_02029f10(mUnk_b618, 0, 0xe0);
    r = new CommuAntennaObj(0);
    mUnk_b61c = r;
    func_0202a088(mUnk_b61c, t, 1, 1);
    func_0202a148(mUnk_b61c, 0);
    func_02029ee4(mUnk_b61c, 0);
    func_02029f10(mUnk_b61c, 0, 0xe0);
    mUnk_b678.func_ov013_02106840(1);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_021023dc() {
    CursorObjBase *p;
    if (mUnk_b5d8[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_b5d8[0] = p;
        func_0208e074(mUnk_b5d8[0], mUnk_b630, 0, 0, 3, 1, 0);
        func_0208e140(mUnk_b5d8[0], 0xd2, 13);
        func_0208e160(mUnk_b5d8[0], 0);
        func_0208e114(mUnk_b5d8[0], 2, 1);
        func_0208fdb4(mUnk_b5d8[0], 1, -112, -16, 112, 16);
        mUnk_b5d8[0]->mUnk_69 = 1;
        func_0208e020(mUnk_b5d8[0], 1);
        func_ov013_021016b4(0, func_02097f74(data_020f474c, 17, 0x00d50002), 0);
    }
    if (mUnk_bda2 != 0 && func_02015280(data_020f18ac) != 0 && func_02015244(data_020f18ac) == 0) {
        if (mUnk_b5d8[1] == 0) {
            p = (CursorObjBase *) ::operator new(0xa4);
            if (p != 0) {
                func_0208e5cc(p, mUnk_b5d8[0]);
                p->mUnk_80 = 0;
            }
            mUnk_b5d8[1] = p;
            func_0208e140(mUnk_b5d8[1], 0, 0xe0);
            func_0208e160(mUnk_b5d8[1], 1);
            func_0208e114(mUnk_b5d8[1], 2, 1);
            func_0208fdb4(mUnk_b5d8[1], 1, -112, -16, 112, 16);
            mUnk_b5d8[1]->mUnk_69 = 1;
            func_0208e020(mUnk_b5d8[1], 1);
            func_ov013_021016b4(1, func_02097f74(data_020f474c, 17, 0x00d5004d), 0);
        }
    } else {
        mUnk_b5d8[1] = 0;
    }
    mUnk_b5d8[2] = 0;
}

void ModeCommu::func_ov013_02102278() {
    CursorObjBase *p;
    if (mUnk_b5d8[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_b5d8[0] = p;
        func_0208e074(mUnk_b5d8[0], mUnk_b630, 0, 0, 3, 1, 0);
        func_0208e140(mUnk_b5d8[0], 0xd2, 13);
        func_0208e160(mUnk_b5d8[0], 0);
        func_0208e114(mUnk_b5d8[0], 2, 1);
        func_0208fdb4(mUnk_b5d8[0], 1, -112, -16, 112, 16);
        mUnk_b5d8[0]->mUnk_69 = 1;
        func_0208e020(mUnk_b5d8[0], 1);
        func_ov013_021016b4(0, func_02097f74(data_020f474c, 17, 0x00d50002), 0);
    }
    if (mUnk_b5d8[1] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e5cc(p, mUnk_b5d8[0]);
            p->mUnk_80 = 0;
        }
        mUnk_b5d8[1] = p;
        func_0208e140(mUnk_b5d8[1], 0, 0xe0);
        func_0208e160(mUnk_b5d8[1], 1);
        func_0208e114(mUnk_b5d8[1], 2, 1);
        func_0208fdb4(mUnk_b5d8[1], 1, -112, -16, 112, 16);
        mUnk_b5d8[1]->mUnk_69 = 1;
        func_0208e020(mUnk_b5d8[1], 1);
        func_ov013_021016b4(1, func_02097f74(data_020f474c, 17, 0x00d5001b), 0);
    }
    mUnk_b5d8[2] = 0;
}

void ModeCommu::func_ov013_0210214c() {
    s32 i;
    CursorObjBase *p;
    if (mUnk_b5e4[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_b5e4[0] = p;
        func_0208e074(mUnk_b5e4[0], mUnk_b634, 0, 0, 3, 1, 0);
        func_0208e140(mUnk_b5e4[0], 0xd2, 13);
        func_0208e160(mUnk_b5e4[0], 0);
        func_0208e114(mUnk_b5e4[0], 2, 1);
        func_0208fdb4(mUnk_b5e4[0], 1, -104, -10, 104, 10);
        mUnk_b5e4[0]->mUnk_69 = 1;
        func_0208e020(mUnk_b5e4[0], 1);
    }
    for (i = 1; i < 5; i++) {
        if (mUnk_b5e4[i] == 0) {
            p = (CursorObjBase *) ::operator new(0xa4);
            if (p != 0) {
                func_0208e5cc(p, mUnk_b5e4[0]);
                p->mUnk_80 = 0;
            }
            mUnk_b5e4[i] = p;
            func_0208e140(mUnk_b5e4[i], 0, 0xe0);
            func_0208e160(mUnk_b5e4[i], i);
            func_0208e114(mUnk_b5e4[i], 2, 1);
            func_0208fdb4(mUnk_b5e4[i], 1, -104, -10, 104, 10);
            mUnk_b5e4[i]->mUnk_69 = 1;
            func_0208e020(mUnk_b5e4[i], 1);
        }
    }
}

void ModeCommu::func_ov013_02101ff8(u32 b, s32 c, s32 d, u32 e) {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    if (mUnk_b5c0 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, "mainmenu/icon_rnet_base4.dat");
        mUnk_b5c0 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, mUnk_b5c0, 0);
        DC_FlushRange(mUnk_b5c0, func_020b4554(&f));
        func_020b5148(&u, mUnk_b5c0, func_020b4554(&f));
        mUnk_b638 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (mUnk_b5f8 == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_b5f8 = p;
        func_0208e074(mUnk_b5f8, mUnk_b638, 0, 2, 2, 1, 1);
        func_0208df64(mUnk_b5f8, 2, 2, -1);
        func_0208e140(mUnk_b5f8, c, d);
        func_0208e160(mUnk_b5f8, 0);
        func_0208e114(mUnk_b5f8, e, 0);
        func_0208fdb4(mUnk_b5f8, 1, -40, -10, 40, 10);
        mUnk_b5f8->mUnk_69 = 1;
        func_0208e020(mUnk_b5f8, 0);
    }
    func_ov013_021013d0(b);
}

void ModeCommu::func_ov013_02101e78() {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    if (mUnk_b5c4 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, "mainmenu/icon_rnet6.dat");
        mUnk_b5c4 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, mUnk_b5c4, 0);
        DC_FlushRange(mUnk_b5c4, func_020b4554(&f));
        func_020b5148(&u, mUnk_b5c4, func_020b4554(&f));
        mUnk_b63c = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (mUnk_b5fc == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_b5fc = p;
        func_0208e074(mUnk_b5fc, mUnk_b63c, 0, 2, 2, 1, 1);
        func_0208df64(mUnk_b5fc, 2, 2, -1);
        func_0208e140(mUnk_b5fc, 0x80, 0x58 - mUnk_bd64);
        func_0208e160(mUnk_b5fc, 0);
        func_0208e114(mUnk_b5fc, 1, 0);
        func_0208fdb4(mUnk_b5fc, 1, -48, -24, 48, 24);
        mUnk_b5fc->mUnk_69 = 1;
        func_0208e020(mUnk_b5fc, 0);
    }
    func_ov013_02101260();
    if (mUnk_b620 != 0) {
        func_02029f5c(mUnk_b620, 0);
        func_02029ee4(mUnk_b620, 1);
        func_0208e448(mUnk_b5fc, mUnk_b620, 31, 7);
    }
}

void ModeCommu::func_ov013_02101d70() {
    Unk020b4f84 u;
    FSFile f;
    Obj *p;
    if (mUnk_b5d0 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, "mainmenu/icon_rnet5.dat");
        mUnk_b5d0 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, mUnk_b5d0, 0);
        DC_FlushRange(mUnk_b5d0, func_020b4554(&f));
        func_020b5148(&u, mUnk_b5d0, func_020b4554(&f));
        mUnk_b640 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (mUnk_b624 == 0) {
        p = new Obj(0);
        mUnk_b624 = p;
        func_0202a088(mUnk_b624, mUnk_b640, 0, 1);
        func_02029f10(mUnk_b624, 0xa1, 0x84 - mUnk_bd64);
        func_0202a148(mUnk_b624, 0);
        func_02029ee4(mUnk_b624, 1);
        func_02029f5c(mUnk_b624, 0);
    }
    func_ov013_02100f94();
}

void ModeCommu::func_ov013_02101c6c() {
    Unk020b4f84 u;
    FSFile f;
    Obj *p;
    if (mUnk_b5d4 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, "mainmenu/icon_rnet9_up.dat");
        mUnk_b5d4 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, mUnk_b5d4, 0);
        DC_FlushRange(mUnk_b5d4, func_020b4554(&f));
        func_020b5148(&u, mUnk_b5d4, func_020b4554(&f));
        mUnk_b644 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (mUnk_b628 == 0) {
        p = new Obj(32);
        mUnk_b628 = p;
        func_0202a088(mUnk_b628, mUnk_b644, 0, 1);
        func_02029f10(mUnk_b628, 0x80 - mUnk_bd66, 0x7c);
        func_0202a148(mUnk_b628, 0);
        func_02029ee4(mUnk_b628, 0);
        func_02029f5c(mUnk_b628, 0);
    }
}

void ModeCommu::func_ov013_02101c38(s32 b, s32 c) {
    CursorObjBase *p = mUnk_b5f8;
    if (p != 0) {
        c = c - mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        if (c > 0xc0) {
            c = 0xc0;
        }
        func_0208e140(p, b, c);
    }
}

void ModeCommu::func_ov013_02101c04() {
    CursorObjBase *p = mUnk_b5fc;
    s32 c;
    if (p != 0) {
        c = 0x58 - mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        func_0208e140(p, 0x80, c);
    }
}

void ModeCommu::func_ov013_02101bc8() {
    Obj *p = mUnk_b624;
    s32 c;
    if (p != 0) {
        c = 0x84 - mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        if (c > 0xc0) {
            c = 0xc0;
        }
        func_02029f10(p, 0xa1, c);
    }
}

void ModeCommu::func_ov013_02101b94() {
    Obj *p = mUnk_b628;
    s32 c;
    if (p != 0) {
        c = 0x80 - mUnk_bd66;
        if (c < 0) {
            c += 0x200;
        }
        func_02029f10(p, c, 0x7c);
    }
}

void ModeCommu::func_ov013_02101b54() {
    CommuAntennaObj *p = mUnk_b618;
    s32 c;
    if (p != 0 && p->mUnk_4d != 0) {
        c = 0xe4 - mUnk_bd66;
        if (c < 0) {
            c += 0x200;
        }
        func_02029f10(p, c, 0x14);
    }
}

void ModeCommu::func_ov013_02101b18() {
    s32 i;
    CursorObjBase *p;
    for (i = 0; i < 3; i++) {
        p = mUnk_b5d8[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_b5d8[i] = 0;
        }
    }
}

void ModeCommu::func_ov013_02101adc() {
    s32 i;
    CursorObjBase *p;
    for (i = 0; i < 5; i++) {
        p = mUnk_b5e4[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_b5e4[i] = 0;
        }
    }
}

void ModeCommu::func_ov013_02101a98() {
    CursorObjBase *p = mUnk_b5f8;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
        mUnk_b5f8 = 0;
    }
    if (mUnk_b5c0 != 0) {
        func_020b20b0(mUnk_b5c0);
        mUnk_b5c0 = 0;
    }
}

void ModeCommu::func_ov013_02101a54() {
    CursorObjBase *p = mUnk_b5fc;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
        mUnk_b5fc = 0;
    }
    if (mUnk_b5c4 != 0) {
        func_020b20b0(mUnk_b5c4);
        mUnk_b5c4 = 0;
    }
}

void ModeCommu::func_ov013_02101a1c() {
    if (mUnk_b624 != 0) {
        delete mUnk_b624;
        mUnk_b624 = 0;
    }
    if (mUnk_b5d0 != 0) {
        func_020b20b0(mUnk_b5d0);
        mUnk_b5d0 = 0;
    }
}

void ModeCommu::func_ov013_021019e4() {
    if (mUnk_b628 != 0) {
        delete mUnk_b628;
        mUnk_b628 = 0;
    }
    if (mUnk_b5d4 != 0) {
        func_020b20b0(mUnk_b5d4);
        mUnk_b5d4 = 0;
    }
}

void ModeCommu::func_ov013_02101878(u32 a) {
    func_02096610(&mUnk_61b8, 8, 2, OFFSET_PTR(u32, this, 0x4638));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, a));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b600->mUnk_20->mUnk_00->mUnk_00 + 0x3c0, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_021016b4(u32 a, u16 *b, s32 c) {
    if (c != 0 && a != 0) {
        func_02096610(&mUnk_61b8, 25, 2, OFFSET_PTR(u32, this, 0x5538) + (a - 1) * 400);
    } else {
        func_02096610(&mUnk_61b8, 25, 4, OFFSET_PTR(u32, this, 0x48b8) + a * 800);
    }
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 1);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  a != 2 ? a * 0xe60 + mUnk_b5d8[a]->mUnk_20->mUnk_00->mUnk_00
                         : mUnk_b5d8[a]->mUnk_20->mUnk_00->mUnk_00 + 0x14a0,
                  mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_0210153c(u32 a, u16 *b) {
    func_02096610(&mUnk_61b8, 19, 2, OFFSET_PTR(u32, this, 0x48b8) + a * 0x130);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 4, 1);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  ((a * 0x26 + 0x40) << 5) + mUnk_b5e4[a]->mUnk_20->mUnk_00->mUnk_00, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_021013d0(u32 a) {
    func_02096610(&mUnk_61b8, 10, 2, OFFSET_PTR(u32, this, 0x48b8));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, a));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b5f8->mUnk_20->mUnk_00->mUnk_00 + 0x600, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02101260() {
    func_02096610(&mUnk_61b8, 8, 4, OFFSET_PTR(u32, this, 0x48b8));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d5002b));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b5fc->mUnk_20->mUnk_00->mUnk_00 + 0x900, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02100f94() {
    func_02096610(&mUnk_61b8, 14, 2, OFFSET_PTR(u32, this, 0x48b8));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d50026));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04, mUnk_b624->mUnk_20->mUnk_00->mUnk_00,
                  mUnk_61b8.mUnk_08);
    data_020f474c->mUnk_18 = mUnk_bd90;
    func_02096610(&mUnk_61b8, 7, 2, OFFSET_PTR(u32, this, 0x4c38));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    if (mUnk_bd90 < 100) {
        func_02096608(&mUnk_61b8, 11, 14, 0);
    } else {
        func_02096608(&mUnk_61b8, 12, 13, 0);
    }
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d50027));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b624->mUnk_20->mUnk_00->mUnk_00 + 0x380, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02100cc0() {
    func_02096610(&mUnk_61b8, 5, 2, OFFSET_PTR(u32, this, 0x48b8));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d50045));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b540.mUnk_48[func_0208eac8(&mUnk_b540, 0x23)]->mUnk_0c24.mUnk_20->mUnk_00->mUnk_00 + 0x380,
                  mUnk_61b8.mUnk_08);
    func_02096610(&mUnk_61b8, 5, 2, OFFSET_PTR(u32, this, 0x49f8));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 17, 0x00d50046));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                  mUnk_b540.mUnk_48[func_0208eac8(&mUnk_b540, 0x24)]->mUnk_0c24.mUnk_20->mUnk_00->mUnk_00 + 0x380,
                  mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02100b00(u16 *b) {
    vu16 z;
    u16 d[2];
    s32 i;
    if (mUnk_bc34 != 0) {
        func_02096610(&mUnk_61b8, 20, 2, OFFSET_PTR(u32, this, 0x48b8));
        func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
        func_02096608(&mUnk_61b8, 5, 6, 0);
        mUnk_61b8.mUnk_00 &= ~2;
        func_020965f8(&mUnk_61b8, 3, 0);
        func_02096524(&mUnk_61b8);
        z = 0;
        MIi_CpuClear16(z, d, 4);
        for (i = 0; i < 12; i++) {
            d[0] = b[i];
            if (i < 4) {
                mUnk_61b8.mUnk_0b = i * 11 + 3;
            } else if (i < 8) {
                mUnk_61b8.mUnk_0b = i * 11 + 12;
            } else {
                mUnk_61b8.mUnk_0b = i * 11 + 21;
            }
            func_020965c8(&mUnk_61b8, &d[0]);
        }
        DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
        func_020b6618(data_020f5008, 150, (s32) GXS_LoadOBJ, (s32) mUnk_61b8.mUnk_04,
                      mUnk_bc34->mUnk_1c->mUnk_20->mUnk_00->mUnk_00 + 0x900, mUnk_61b8.mUnk_08);
    }
}

void ModeCommu::func_ov013_021009ac(u16 *a) {
    u32 *q;
    func_02096610(&mUnk_61b8, 24, 8, OFFSET_PTR(u32, this, 0x1238));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 3);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 2, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, a);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    q = mUnk_61b8.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_b41c)) + 0xe0,
                  mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02100858(u16 *b) {
    u32 *q;
    func_02096610(&mUnk_61b8, 22, 10, (u32 *) pad_1238);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 3);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 2, 4);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    q = mUnk_61b8.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_b41c)) + 0xc0,
                  mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02100648(s32 b) {
    u32 *q;
    func_02096610(&mUnk_61b8, 28, 6, (u32 *) pad_1238);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 5, 6, 1);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 8, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    data_020f474c->mUnk_20 = (u32) mUnk_bc58 + 0x18;
    data_020f474c->mUnk_24 = (u32) func_ov015_0210a354(func_ov015_02108e24(b));
    func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5003a));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    q = mUnk_61b8.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_b41c)) + 0x40,
                  mUnk_61b8.mUnk_08);
    func_02096610(&mUnk_61b8, 24, 2, (u32 *) pad_1238);
    func_020965f8(&mUnk_61b8, 0, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096608(&mUnk_61b8, 1, 2, 3);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5003d));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    q = mUnk_61b8.mUnk_04;
    func_020c4b5c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_b41c)) + 0x15e0,
                  mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_021004f0(u16 *b) {
    u32 *q;
    func_02096610(&mUnk_61b8, 12, 2, (u32 *) pad_1238);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 14, 10);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 2, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    q = mUnk_61b8.mUnk_04;
    func_020c4a8c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_b444)) + 0x600,
                  mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_02100398(u16 *a) {
    u32 *q;
    func_02096610(&mUnk_61b8, 25, 4, OFFSET_PTR(u32, this, 0x1238));
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 2, 3, 1);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 2, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, a);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    q = mUnk_61b8.mUnk_04;
    func_020c4a8c(q, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_b444)) + 0x900,
                  mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_021000f4(s32 b) {
    s32 n;
    if (b >= 0 && b < 7) {
        n = b + 0x1039;
        func_02096610(&mUnk_61b8, 23, 2, (u32 *) pad_1238);
        func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
        func_02096608(&mUnk_61b8, 2, 3, 0);
        mUnk_61b8.mUnk_00 &= ~2;
        func_020965f8(&mUnk_61b8, 0, 0);
        func_020965e8(&mUnk_61b8, 0, 2);
        func_02096524(&mUnk_61b8);
        func_020965c8(&mUnk_61b8, func_02015408(data_020f18ac, n));
        DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
        func_020c4bc4(mUnk_61b8.mUnk_04, 32, mUnk_61b8.mUnk_08);
        func_02096610(&mUnk_61b8, 15, 2, (u32 *) pad_1238);
        func_02096608(&mUnk_61b8, 2, 4, 0);
        func_02096524(&mUnk_61b8);
        func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 5, func_02015348(data_020f18ac, n)));
        DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
        func_020c4bc4(mUnk_61b8.mUnk_04, 0x5e0, mUnk_61b8.mUnk_08);
        func_02096610(&mUnk_61b8, 15, 2, (u32 *) pad_1238);
        func_02096608(&mUnk_61b8, 2, 4, 0);
        func_02096524(&mUnk_61b8);
        func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd50003));
        mUnk_61b8.mUnk_0b = 40;
        func_020965c8(&mUnk_61b8, func_02015380(data_020f18ac, n));
        DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
        func_020c4bc4(mUnk_61b8.mUnk_04, 0x9a0, mUnk_61b8.mUnk_08);
        func_02096610(&mUnk_61b8, 26, 10, (u32 *) pad_1238);
        func_02096608(&mUnk_61b8, 1, 5, 0);
        func_02096524(&mUnk_61b8);
        func_020965c8(&mUnk_61b8, func_020153c4(data_020f18ac, n));
        DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
        func_020c4bc4(mUnk_61b8.mUnk_04, 0xd60, mUnk_61b8.mUnk_08);
    }
}

void ModeCommu::func_ov013_020fff18(s32 b, s32 c) {
    func_02096610(&mUnk_61b8, 26, 3, (u32 *) pad_1238);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 4);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, data_ov013_021075d0[b].mUnk_00));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020c4bc4(mUnk_61b8.mUnk_04, 32, mUnk_61b8.mUnk_08);
    data_020f474c->mUnk_18 = c;
    func_02096610(&mUnk_61b8, 26, 16, (u32 *) pad_1238);
    func_02096608(&mUnk_61b8, 3, 4, 0);
    func_020965f8(&mUnk_61b8, 0, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, data_ov013_021075d0[b].mUnk_04));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020c4bc4(mUnk_61b8.mUnk_04, 0x9e0, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_020ffc40(s32 b) {
    func_02096610(&mUnk_61b8, 26, 3, (u32 *) pad_1238);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 4);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5003f));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020c4bc4(mUnk_61b8.mUnk_04, 32, mUnk_61b8.mUnk_08);
    func_02096610(&mUnk_61b8, 28, 6, (u32 *) pad_1238);
    func_020965f8(&mUnk_61b8, 0, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096608(&mUnk_61b8, 3, 4, 0);
    func_02096524(&mUnk_61b8);
    data_020f474c->mUnk_20 = (u32) mUnk_bc58 + 0x18;
    data_020f474c->mUnk_24 = (u32) func_ov015_0210a354(func_ov015_02108e24(b));
    func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd50040));
    mUnk_61b8.mUnk_0b = 100;
    func_020965c8(&mUnk_61b8, (u16 *) ((u8 *) mUnk_bc58 + 0x18));
    func_020964f8(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5004c));
    mUnk_61b8.mUnk_0b = 100;
    func_020965c8(&mUnk_61b8, func_ov015_0210a354(func_ov015_02108e24(b)));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020c4bc4(mUnk_61b8.mUnk_04, 0x9e0, mUnk_61b8.mUnk_08);
    func_02096610(&mUnk_61b8, 28, 4, (u32 *) pad_1238);
    func_020965f8(&mUnk_61b8, 0, 0);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_020965c8(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd50041));
    mUnk_61b8.mUnk_0b = 100;
    func_020965c8(&mUnk_61b8, (u16 *) &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]] + 1);
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020c4bc4(mUnk_61b8.mUnk_04, 0x1ee0, mUnk_61b8.mUnk_08);
}

void ModeCommu::func_ov013_020ffaec() {
    func_02096610(&mUnk_61b8, 26, 3, (u32 *) pad_1238);
    func_02096468(&mUnk_61b8, func_ov013_02100398_inline()->mUnk_00);
    func_02096608(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mUnk_00 &= ~2;
    func_020965f8(&mUnk_61b8, 0, 4);
    func_020965e8(&mUnk_61b8, 0, 0);
    func_02096524(&mUnk_61b8);
    func_02096594(&mUnk_61b8, func_02097f74(data_020f474c, 0x11, 0xd5004e));
    DC_FlushRange(mUnk_61b8.mUnk_04, mUnk_61b8.mUnk_08);
    func_020c4bc4(mUnk_61b8.mUnk_04, 32, mUnk_61b8.mUnk_08);
}

s32 ModeCommu::func_ov013_020ffa98(s32 b, s32 c) {
    s32 r = -1;
    s32 i;
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        for (i = 0; i < 3; i++) {
            if (mUnk_b5d8[i] != 0 && func_0208fd3c(mUnk_b5d8[i], b, c)) {
                r = i;
            }
        }
    }
    return r;
}

s32 ModeCommu::func_ov013_020ffa38(s32 b, s32 c) {
    s32 r = -1;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            if (func_0208fd3c(mUnk_b5e4[(mUnk_bd7c + i) % 5], b, c)) {
                r = i;
            }
        }
    }
    return r;
}

s32 ModeCommu::func_ov013_020ff9e4(s32 a, s32 b) {
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        if (func_0208fd3c(mUnk_b600, a, b)) {
            return 1;
        }
    }
    if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
        return 1;
    }
    return 0;
}

void ModeCommu::func_ov013_020ff940() {
    switch (mUnk_bd68) {
        case 1:
            mUnk_bd64 -= 10;
            if (mUnk_bd64 < 0) {
                mUnk_bd64 += 0x200;
            }
            if (mUnk_bd64 <= 0x100) {
                mUnk_bd64 = 0x100;
                mUnk_bd68 = 0;
            }
            mUnk_bd64 &= 0x1ff;
            func_020b66c8(data_020f5008, 0x60, 0, mUnk_bd64);
            break;
        case 2:
            mUnk_bd64 -= 10;
            if (mUnk_bd64 <= 0) {
                mUnk_bd64 = 0;
                mUnk_bd68 = 0;
            }
            mUnk_bd64 &= 0x1ff;
            func_020b66c8(data_020f5008, 0x60, 0, mUnk_bd64);
            break;
    }
}

void ModeCommu::func_ov013_020ff89c() {
    switch (mUnk_bd69) {
        case 1:
            mUnk_bd66 = (mUnk_bd66 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x7f, mUnk_bd66, 0);
            func_020b66c8(data_020f5008, 0x80, mUnk_bd66, 0);
            if (mUnk_bd66 == 0x100) {
                mUnk_bd69 = 0;
            }
            break;
        case 2:
            mUnk_bd66 = (mUnk_bd66 - 32) & 0x1ff;
            func_020b66c8(data_020f5008, 0x7f, mUnk_bd66, 0);
            func_020b66c8(data_020f5008, 0x80, mUnk_bd66, 0);
            if (mUnk_bd66 == 0) {
                mUnk_bd69 = 0;
            }
            break;
    }
    func_ov013_020fa758();
}

void ModeCommu::func_ov013_020ff848() {
    s32 b = mUnk_bd6b;
    s32 c = mUnk_bd6a;
    if (c > b) {
        mUnk_bd6a = c - 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, mUnk_bd6a, 16 - mUnk_bd6a);
    } else if (c < b) {
        mUnk_bd6a = c + 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, mUnk_bd6a, 16 - mUnk_bd6a);
    }
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020ff10c(s32 b, s32 c) {
    s32 i;
    switch (mUnk_bd6e) {
        case 0:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    data_020f18c8->mUnk_14605 = 0;
                    data_020f18c8->mUnk_14604 = 0;
                    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
                    mUnk_bd6b = 0;
                    if (mUnk_bd90 != 0) {
                        s32 z = 0;
                        s32 y = 0;
                        func_ov013_02102278();
                        for (i = 0; i < 2; i++) {
                            s32 k = i * 56;
                            func_0208e140(mUnk_b5d8[i], 0x80, (s16) (k - 52));
                            func_0208e468(mUnk_b5d8[i], 0x80, k + 60, z, 8);
                            func_0208e020(mUnk_b5d8[i], y);
                        }
                    } else {
                        s32 z = 0;
                        s32 y = 0;
                        func_ov013_021023dc();
                        for (i = 0; i < 2; i++) {
                            if (mUnk_b5d8[i] != 0) {
                                s32 k = i * 56;
                                func_0208e140(mUnk_b5d8[i], 0x80, (s16) (k - 52));
                                func_0208e468(mUnk_b5d8[i], 0x80, k + 60, z, 8);
                                func_0208e020(mUnk_b5d8[i], y);
                            }
                        }
                    }
                    if (mUnk_bda1 == 0) {
                        func_0208df34(mUnk_b5d8[0], 1);
                    }
                    func_ov013_02101878(0x00d50015);
                    func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50004));
                    mUnk_bd6e = 1;
                }
            }
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                }
            }
            if (i == 3) {
                mUnk_bd6e = 4;
                mUnk_bd60 = 0;
            }
            break;
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            }
            if (mUnk_bda2 == 0) {
                if (func_02015280(data_020f18ac)) {
                    if (func_02015244(data_020f18ac) == 0) {
                        if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x520) == 0x520) {
                            func_020152f4(data_020f18ac, 1);
                            mUnk_bda2 = 1;
                            mUnk_009c.func_v2(0x86);
                            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                            func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50053));
                            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
                            mUnk_bd6e = 5;
                        }
                    }
                }
            }
            mUnk_bd5c = func_ov013_020ffa98(b, c);
            if (mUnk_bd5c != -1) {
                if (mUnk_bd5c == 0 && mUnk_bda1 == 0) {
                    if (mUnk_bd60 == 0) {
                        func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50047));
                        mUnk_008c.func_v2(0x20);
                        mUnk_bd60 = 90;
                    }
                } else {
                    func_0208df44(mUnk_b5d8[mUnk_bd5c], 0, 2, 2, 0, 0);
                    mUnk_bd6e = 8;
                    mUnk_008c.func_v2(29);
                    if (mUnk_bd5c == 1) {
                        mUnk_b678.func_ov013_02106840(10);
                        mUnk_bd6b = 16;
                    } else if (mUnk_bd5c == 2) {
                        mUnk_b678.func_ov013_02106840(10);
                        mUnk_bd6b = 16;
                    }
                }
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            }
            break;
        case 8:
            if (mUnk_b5d8[mUnk_bd5c]->mUnk_64 == 0) {
                s32 z = 0;
                if (mUnk_bd90 != 0) {
                    for (i = 0; i < 2; i++) {
                        if (mUnk_b5d8[i] != 0) {
                            func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, z, 8);
                        }
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        if (mUnk_b5d8[i] != 0) {
                            func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, z, 8);
                        }
                    }
                }
                mUnk_bd6e = 9;
            }
            break;
        case 9: {
            s32 t = 1;
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                    func_0208e020(p, t);
                }
            }
            if (i == 3) {
                func_ov013_02101b18();
                if (mUnk_bd90 != 0) {
                    switch (mUnk_bd5c) {
                        case 0:
                            func_ov013_020fafb4(1);
                            break;
                        case 1:
                            func_ov013_020fafb4(11);
                            break;
                    }
                } else {
                    switch (mUnk_bd5c) {
                        case 0:
                            func_ov013_020fafb4(1);
                            break;
                        case 1:
                            func_ov013_020fafb4(16);
                            break;
                    }
                }
            }
            break;
        }
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_02020214(this, 60);
                func_020201f0(this, 60);
                func_v85(60);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
        case 5:
            if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_bd6e = 12;
            }
            break;
        case 12:
            data_020f4754->mUnk_30 = 0x20;
            mUnk_627c = func_0209accc(7);
            func_02099b40(mUnk_627c, 2);
            func_02099e20(mUnk_627c, 0x012e0016);
            mUnk_bd6e = 13;
            mUnk_bd9c = 0;
            mUnk_bda0 = 0;
            break;
        case 13: {
            s32 s;
            if (mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                func_0201579c(data_020f18ac, mUnk_bd98);
                s = func_02001dd8(data_020f187c, mUnk_bd98, 0x260c, 0, 0);
                mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        }
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    mUnk_bd6e = 15;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 15:
            func_ov013_02102fd0(0x00d50054);
            mUnk_bd6e = 16;
            break;
        case 16:
            if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_008c.func_v2(0x20);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                for (i = 0; i < 2; i++) {
                    if (mUnk_b5d8[i] != 0) {
                        func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, 0, 8);
                    }
                }
                mUnk_bd6e = 17;
            }
            break;
        case 17: {
            s32 t = 1;
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                    func_0208e020(p, t);
                }
            }
            if (i == 3) {
                func_ov013_02101b18();
                func_ov013_020fafb4(0);
            }
            break;
        }
    }
    func_02098b48(&mUnk_6210);
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020feab8(s32 b, s32 c) {
    s32 d = 1;
    if (mUnk_b5b0 != 0) {
        func_0208e6f4(mUnk_b5b0);
    }
    switch (mUnk_bd6e) {
        case 0: {
            s32 i;
            s32 e = 0;
            s32 f = -0x56;
            s32 g = 0;
            if (mUnk_b5b0 == 0) {
                mUnk_b5b0 = new UnkStruct_0208e818B;
                func_0208e818(mUnk_b5b0, (s32) "mainmenu/icon_haishin.dat");
                func_02029f10(&mUnk_b5b0->mUnk_0e00, 24, -0x20);
                func_02029f5c(&mUnk_b5b0->mUnk_0e00, 0);
                func_0208e6e0(mUnk_b5b0, 22, 21);
            }
            func_ov013_02102c84(1);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50005));
            if (mUnk_bd30 == 0) {
                mUnk_bd30 = (u16 **) func_020b20e8(0x1c);
            }
            mUnk_bd78 = 0;
            for (i = 0; i < 7; i++) {
                s32 h = i + 0x1039;
                if (func_02015550(data_020f18ac, h)) {
                    mUnk_bd30[mUnk_bd78] = func_02015408(data_020f18ac, h);
                    mUnk_bd34[mUnk_bd78] = i;
                    mUnk_bd78 += 1;
                }
            }
            func_ov013_020fabac(mUnk_bd78, mUnk_bd30);
            for (i = 0; i < 5; i++) {
                if (func_02015500(data_020f18ac, mUnk_bd34[i] + 0x1039)) {
                    func_02029f5c(mUnk_b604[i], e);
                } else {
                    func_02029f5c(mUnk_b604[i], 1);
                }
                func_0208e448(mUnk_b5e4[i], mUnk_b604[i], f, g);
                if (!func_02019824(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]])) {
                    func_0208df34(mUnk_b5e4[i], 1);
                }
            }
            mUnk_bd6e = 1;
            break;
        }
        case 1: {
            s32 i;
            for (i = 0; i < 4; i++) {
                CursorObjBase *p = mUnk_b5e4[i];
                if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                    d = 0;
                }
            }
            if (d == 1) {
                mUnk_bd6e = 4;
            }
            break;
        }
        case 3: {
            UnkStruct_0208e818 *p;
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
                mUnk_bd60 = 0;
                mUnk_b5b0->mUnk_0e4c = 4;
                p = mUnk_b5b0;
                p->mUnk_0e50 = 8;
                p->mUnk_0e52 = 0;
                mUnk_bd69 = 1;
            }
            break;
        }
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            }
            func_ov013_020fa848(b, c, mUnk_bd30);
            if (mUnk_bd5c != -1) {
                if (func_02019824(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]])) {
                    UnkStruct_0208e818 *p;
                    s32 r = (mUnk_bd7c + mUnk_bd5c) % 5;
                    func_0208df44(mUnk_b5e4[r], 0, 2, 2, 0, 0);
                    mUnk_008c.func_v2(0x23);
                    func_ov013_021000f4(mUnk_bd34[mUnk_bd7c + mUnk_bd5c]);
                    func_ov013_020fa788(mUnk_bd34[mUnk_bd7c + mUnk_bd5c]);
                    mUnk_b5b0->mUnk_0e4c = 3;
                    p = mUnk_b5b0;
                    p->mUnk_0e50 = 8;
                    p->mUnk_0e52 = 0;
                    mUnk_bd69 = 2;
                    mUnk_bd6e = 8;
                } else if (mUnk_bd60 == 0) {
                    func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50048));
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd60 = 90;
                }
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            }
            break;
        case 8: {
            s32 r = (mUnk_bd7c + mUnk_bd5c) % 5;
            if (mUnk_b5e4[r]->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000c));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 9;
            }
            break;
        }
        case 9:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                s32 i;
                s32 h = 4;
                s32 z = 0;
                if ((u32) mUnk_bd78 < 5) {
                    h = mUnk_bd78;
                }
                for (i = 0; i < h; i++) {
                    s32 v = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], v, i * 28 + 156, z, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 11;
            }
            break;
        case 11: {
            s32 i = 0;
            s32 h = mUnk_bd7c;
            s32 z = 0;
            for (; i < 4; i++) {
                CursorObjBase *p = mUnk_b5e4[(h + i) % 5];
                if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                    d = z;
                }
            }
            if (d == 1) {
                for (i = 0; i < 5; i++) {
                    func_0208e448(mUnk_b5e4[i], 0, 0, 0);
                    func_0208e020(mUnk_b5e4[i], 1);
                    func_02029f5c(mUnk_b604[i], 1);
                }
                func_ov013_02101adc();
                func_ov013_020fa788(-1);
                if (mUnk_bd30 != 0) {
                    func_020b20b0(mUnk_bd30);
                    mUnk_bd30 = 0;
                }
                if (mUnk_b5b0 != 0) {
                    delete mUnk_b5b0;
                    mUnk_b5b0 = 0;
                }
                func_ov013_020fafb4(0);
            }
            break;
        }
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    func_0201e320(data_020f18c8, mUnk_bd34[mUnk_bd7c + mUnk_bd5c] + 0x1039);
                    return data_020f18f8;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fe7e4(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 1;
            break;
        case 1:
            if (func_ov015_021086a8((u8 *) mUnk_bc48, func_ov013_02106f20, (u32) mUnk_bc44) == 0) {
                func_ov013_020faf98(0);
                func_ov015_02108784();
            } else {
                mUnk_009c.func_v2(0x85);
                func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50006));
                func_ov013_02101878(0xd50016);
                func_02029f10(mUnk_b618, 0xf0, 0xb4);
                mUnk_b618->mUnk_4c = 0;
                mUnk_b618->func_ov013_02106eb8(1);
                mUnk_b678.func_ov013_02106840(4);
                mUnk_bd6e = 4;
            }
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else if (mUnk_bd60 == 0) {
                if (mUnk_bc3c == 2 || mUnk_bc3c == 4) {
                    if (func_ov015_02108400()) {
                        func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50007));
                        mUnk_b678.func_ov013_02106840(5);
                        mUnk_b688.func_ov013_02105e08(0);
                        mUnk_bd60 = 60;
                        mUnk_009c.func_v2(0x86);
                    }
                } else if (mUnk_bc3c == 5) {
                    func_ov013_020faf98(0);
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.func_v4(0);
                    func_ov015_02108784();
                }
            } else if ((s8) mUnk_b678.mUnk_04[0]->mUnk_2e8 == 5 && (s8) mUnk_b678.mUnk_04[1]->mUnk_2e8 == 5) {
                mUnk_bd60--;
                if (mUnk_bd60 == 0) {
                    func_ov013_020fafb4(3);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 0x11, 0xd5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_009c.func_v4(0);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fe45c(s32 b, s32 c) {
    u8 *p = func_ov015_02108400();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac((u16 *) (p + 0x2c));
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(0x00d50018, 0x80, 0x68, 0);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                if (p != 0) {
                    func_ov013_021009ac((u16 *) (p + 0x2c));
                }
                func_0208e020(mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_008c.func_v2(29);
                    mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mUnk_64 == 0) {
                func_0208e020(mUnk_b5f8, 1);
                if (func_02015550(data_020f18ac, func_ov013_020fa55c((p + 4)) + 0x1039)) {
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50013));
                    func_ov013_020fade4(1, 24, 49, 232, 134);
                    mUnk_bd6e = 6;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 1) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(mUnk_b5f8, 1);
                func_ov013_020fafb4(4);
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(mUnk_b5f8, 1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fe158(s32 b, s32 c) {
    if (mUnk_bc40 != 0) {
        mUnk_bc40 -= 1;
    }
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bc40 = 0x1c20;
            mUnk_bd6e = 4;
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
            mUnk_b688.func_ov013_02105de4(1);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd70 = 0;
            mUnk_bd60 = 15;
            mUnk_009c.func_v2(0x87);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else {
                s32 n = func_ov015_021084a4() * 7 / func_ov015_02108490();
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                } else if (mUnk_bd70 < n) {
                    mUnk_bd70 += 1;
                    mUnk_bd60 = 15;
                    mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                }
                if (mUnk_bd70 == 7 && mUnk_bc3c == 4) {
                    Unk020b0aa8A s;
                    mUnk_bc4c = func_ov015_0210847c();
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_020b0bdc(&s, mUnk_bc48, mUnk_bc4c);
                    if (func_020b0b0c(&s) && func_ov015_02108440()) {
                        func_ov013_020fa500((Unk020fa500B *) func_020b0b58(&s, 0));
                        func_ov015_02108784();
                        func_ov013_020fafb4(7);
                    } else {
                        mUnk_009c.func_v4(0);
                        func_ov015_02108784();
                        func_ov013_020faf98(1);
                    }
                } else if (mUnk_bc3c == 5 || mUnk_bc40 == 0) {
                    func_ov013_020faf98(0);
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.func_v4(0);
                    func_ov015_02108784();
                } else if (n < 7 && func_ov015_0210842c() <= 1) {
                    func_ov013_020fafb4(8);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    mUnk_009c.func_v4(0);
                    func_v85(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    func_ov015_02108784();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fdcec(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0: {
            Unk020b0aa8A s;
            Unk020b4f84 t;
            mUnk_bc50 = func_0209ade8(mUnk_bc48, 0);
            if (mUnk_bc50 == 0) {
                func_ov013_020faf98(0);
                break;
            }
            func_020b0bdc(&s, mUnk_bc48, mUnk_bc4c);
            if (func_020b0b0c(&s)) {
                Unk020b0aa8B *p = (Unk020b0aa8B *) func_020b0b58(&s, 0);
                u8 *q = func_020b0b58(&s, 0) + p->mUnk_10;
                s32 r = p->mUnk_14;
                u16 *u;
                s32 i;
                func_020b5124(&t);
                func_020b5148(&t, q, r);
                mUnk_bd54 =
                    func_02015550(data_020f18ac, func_ov013_020fa55c(func_020b4fb0(&t, data_ov013_02107ea0)) + 0x1039);
                u = func_020b0b28(&s);
                for (i = 0;; i++) {
                    mUnk_bc66[i] = u[i];
                    if (mUnk_bc66[i] == 0) {
                        break;
                    }
                }
            } else {
                func_ov013_020faf98(0);
                break;
            }
            mUnk_b678.func_ov013_02106840(5);
            mUnk_b688.func_ov013_02105e08(0);
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac(mUnk_bc66);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(0x00d50018, 0x80, 0x68, 0);
            mUnk_bd6e = 1;
            break;
        }
        case 1:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    data_020f18c8->mUnk_14605 = 0;
                    data_020f18c8->mUnk_14604 = 0;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(mUnk_bc66);
                func_0208e020(mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_008c.func_v2(29);
                    mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mUnk_64 == 0) {
                func_0208e020(mUnk_b5f8, 1);
                if (mUnk_bd54 != 0) {
                    func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50013));
                    func_ov013_020fade4(1, 24, 49, 232, 134);
                    mUnk_bd6e = 6;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 1) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(mUnk_b5f8, 1);
                if (func_0209ade8(mUnk_bc48, 0)) {
                    func_ov013_020fafb4(6);
                } else {
                    func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(mUnk_b5f8, 1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fdb10(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
            mUnk_b688.func_ov013_02105de4(1);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd70 = 0;
            mUnk_bd60 = 15;
            mUnk_009c.func_v2(0x87);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c) == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                    if (mUnk_bd60 == 0) {
                        mUnk_bd60 = 15;
                        mUnk_bd70 += 1;
                        mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                    }
                }
                if (mUnk_bc50 == 0) {
                    func_ov013_020faf98(0);
                } else if (mUnk_bd70 == 7) {
                    func_ov013_020fafb4(7);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    func_02020214(this, 60);
                    func_020201f0(this, 60);
                    func_v85(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

static inline void func_ov013_020fd7b0_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd7b0(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_008c.func_v2(0x88);
            mUnk_b678.func_ov013_02106840(8);
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b688.mUnk_00.func_ov013_02105d88(1, 0);
            func_ov013_02101878(0x00d50017);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5000b));
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fd7b0_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_bd60 = 120;
            mUnk_bd6e = 12;
            break;
        case 12:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            } else {
                data_020f4754->mUnk_30 = 0x20;
                mUnk_627c = func_0209accc(7);
                func_02099b40(mUnk_627c, 2);
                func_02099e20(mUnk_627c, 0x012e0016);
                mUnk_bd6e = 13;
                mUnk_bd9c = 0;
                mUnk_bda0 = 0;
            }
            break;
        case 13: {
            s32 s;
            if (mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                Unk020b0aa8A t;
                func_020b0bdc(&t, mUnk_bc48, mUnk_bc4c);
                if (mUnk_bd9c != func_020b0bb0(&t)) {
                    Unk020f18ac *g = data_020f18ac;
                    Unk020f187c *h;
                    func_020155c8(g, (Unk020155c8 *) func_020b0b58(&t, mUnk_bd9c));
                    h = data_020f187c;
                    s = func_02001d80(h, func_020b0b58(&t, mUnk_bd9c), func_020b0b78(&t, mUnk_bd9c),
                                      func_020b0b3c(&t, mUnk_bd9c));
                    mUnk_bd9c += 1;
                } else {
                    mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                    func_0201579c(data_020f18ac, mUnk_bd98);
                    s = func_02001dd8(data_020f187c, mUnk_bd98, 0x260c, 0, 0);
                    mUnk_bd6e = 14;
                }
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        }
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    data_020f474c->mUnk_20 = (u32) mUnk_bc66;
                    func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000d));
                    func_ov013_020fade4(0, 24, 49, 232, 134);
                    mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            data_020f4754->mUnk_30 = 0x20;
            mUnk_627c = func_0209accc(7);
            func_02099b40(mUnk_627c, 2);
            func_02099e20(mUnk_627c, 0x012e001e);
            mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    func_02098b48(&mUnk_6210);
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd61c(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd62 = 0x1c20;
            mUnk_bd6e = 4;
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000f));
            func_ov013_020fade4(0, 24, 49, 232, 134);
            func_02029f10(mUnk_b61c, 200, 104);
            mUnk_b61c->func_ov013_02106eb8(1);
            break;
        case 4:
            if (func_ov015_021084a4() * 7 / func_ov015_02108490() == 7 || func_ov015_0210842c() > 1) {
                func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d50010));
                mUnk_bd60 = 60;
                mUnk_bd6e = 10;
            } else {
                mUnk_bd62 -= 1;
                if (mUnk_bd62 == 0) {
                    mUnk_b61c->func_ov013_02106eb8(0);
                    func_ov013_020faeac();
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.func_v4(0);
                    func_ov015_02108784();
                    func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            mUnk_b61c->func_ov013_02106eb8(0);
            func_ov013_020faeac();
            func_ov013_020fafb4(mUnk_bd6d);
            mUnk_bd6e = 4;
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd4c4(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b678.func_ov013_02106840(9);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, data_ov013_021071cc[mUnk_bd74]));
            func_ov013_02101878(0x00d50016);
            mUnk_bd60 = 60;
            break;
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
                break;
            }
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_008c.func_v2(0x20);
                mUnk_bd6e = 10;
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_008c.func_v2(0x20);
                mUnk_bd6e = 10;
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                func_02020214(this, 60);
                func_020201f0(this, 60);
                func_v85(60);
                mUnk_bd6e = 21;
            }
            break;
        case 21:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    return data_020f18fc;
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd3dc(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            if (func_02020278(this)) {
                if (func_0202025c(this)) {
                    if (func_02098a3c(data_020f4754, mUnk_627c)) {
                        delete mUnk_627c;
                        mUnk_627c = 0;
                    }
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x0a00;
                    func_ov013_02102ee8(data_ov013_02107f10, 0, 0);
                    func_ov013_02102e28(data_ov013_02107f10);
                    mUnk_bd6e = 1;
                    func_020202dc(this, 1);
                }
            }
            break;
        case 1:
            if (func_02020278(this)) {
                data_020f4754->mUnk_30 = 0x20;
                mUnk_627c = func_0209accc(6);
                func_02099b40(mUnk_627c, 1);
                func_02099e20(mUnk_627c, 0x012e0069);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            break;
    }
    func_02098b48(&mUnk_6210);
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fd164(s32 b, s32 c) {
    func_ov013_02101bc8();
    switch (mUnk_bd6e) {
        case 0:
            func_ov013_020fa420(0x00461028, 20);
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 30, 16, 16);
            mUnk_bc18.func_ov013_021055fc(1);
            func_ov013_02102ee8(data_ov013_02107ec8, 128, 0);
            mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            func_ov013_02101d70();
            func_ov013_02102c84(3);
            mUnk_bd69 = 2;
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
            func_ov013_020fff18(mUnk_bd94, 0);
            mUnk_bd6e = 2;
            break;
        case 2:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_bd6e = 4;
                    switch (mUnk_bd94) {
                        case 0:
                        case 1:
                            mUnk_bc18.func_ov013_021055fc(2);
                            break;
                        case 2:
                        case 3:
                            mUnk_bc18.func_ov013_021055fc(3);
                            break;
                        case 4:
                        case 5:
                            mUnk_bc18.func_ov013_021055fc(4);
                            break;
                        case 6:
                        case 7:
                            mUnk_bc18.func_ov013_021055fc(5);
                            break;
                        case 8:
                            mUnk_bc18.func_ov013_021055fc(6);
                            break;
                    }
                }
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bc18.func_ov013_021055fc(8);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                mUnk_bc18.func_ov013_021055fc(8);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 9;
                mUnk_008c.func_v2(0x1d);
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_020fafb4(12);
            }
            break;
        case 11:
            if (mUnk_b600->mUnk_64 == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_020faeec();
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fcb10(s32 b, s32 c) {
    func_ov013_02101c04();
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
            mUnk_bd68 = 2;
            func_ov013_02101878(0x00d50016);
            mUnk_bd69 = 2;
            func_ov013_02102964(1);
            func_ov013_020fff18(9, 0);
            if (mUnk_bd6d == 14) {
                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50030));
                mUnk_bd6e = 1;
            } else {
                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5002c));
                func_ov013_02101e78();
                mUnk_bd60 = 30;
                mUnk_bd6e = 4;
            }
            break;
        case 1:
            if (mUnk_bc64 == 0) {
                mUnk_bd60 = 10;
                mUnk_bd6e = 6;
            }
            break;
        case 4:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                    break;
                }
                if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                    mUnk_bd6e = 10;
                    mUnk_008c.func_v2(0x20);
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    if (func_0208fd3c(mUnk_b5fc, b, c)) {
                        func_0208df44(mUnk_b5fc, 0, 2, 1, 0, 0);
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 5;
                        mUnk_008c.func_v2(29);
                    }
                }
            }
            break;
        case 5:
            if (mUnk_b5fc->mUnk_64 == 0) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101a54();
                    func_02029f5c(mUnk_b620, 1);
                    mUnk_bd60 = 10;
                    mUnk_bd6e = 6;
                }
            }
            break;
        case 6:
            mUnk_bd60 -= 1;
            if (mUnk_bd60 == 0) {
                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50030));
                func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d5002f));
                func_ov013_02102964(2);
                func_ov013_020fff18(10, 0);
                mUnk_bd69 = 2;
                mUnk_bd6e = 7;
                mUnk_009c.func_v2(0x85);
                mUnk_bd60 = 0xe10;
                mUnk_bd6f = 1;
                func_ov013_020fa440();
                func_ov015_02109048();
                func_02029f10(mUnk_b618, 0, 0xe0);
                mUnk_b618->mUnk_4c = 1;
                mUnk_b618->func_ov013_02106eb8(1);
                mUnk_bc64 = 1;
            }
            break;
        case 7:
            if (func_ov013_020ff9e4(b, c)) {
                if (mUnk_bd69 == 0) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                    mUnk_bd6e = 10;
                    mUnk_008c.func_v2(0x20);
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                }
            } else {
                switch (mUnk_bd6f) {
                    case 1:
                        if (func_ov015_02108e80()) {
                            mUnk_bd6f = 2;
                            func_ov015_02108dc8();
                            func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d50032));
                            func_ov013_020fff18(11, 0);
                            mUnk_008c.func_v2(0x86);
                            mUnk_bd60 = 0x1c20;
                            mUnk_bd6f = 4;
                        } else {
                            mUnk_bd60 -= 1;
                            if (mUnk_bd60 == 0) {
                                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                                func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d50033));
                                mUnk_bd6f = 6;
                                mUnk_bd60 = 60;
                                mUnk_009c.func_v4(0);
                                if (mUnk_bc64 != 0) {
                                    func_ov015_02108c9c();
                                }
                            }
                        }
                        break;
                    case 4:
                        mUnk_bd60 -= 1;
                        if (mUnk_bd60 == 0 || func_ov015_02108d04() == 0) {
                            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d50034));
                            mUnk_bd6f = 7;
                            mUnk_bd60 = 60;
                            mUnk_009c.func_v4(0);
                            if (mUnk_bc64 != 0) {
                                func_ov015_02108c9c();
                            }
                        } else if (func_ov015_02108e5c()) {
                            mUnk_008c.func_v2(0x39);
                            func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d5004b));
                            mUnk_bd60 = 30;
                            mUnk_bd6f = 5;
                        }
                        break;
                    case 5:
                        if (func_ov015_02108cec()) {
                            if (mUnk_bd60 != 0) {
                                mUnk_bd60 -= 1;
                            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                                s32 r;
                                mUnk_008c.func_v2(29);
                                r = func_ov015_02108e5c();
                                if (r == 1) {
                                    mUnk_bc60 = 0;
                                    func_ov015_02108ec0(func_ov015_02108e24(0));
                                    mUnk_bd6e = 8;
                                } else {
                                    mUnk_bc60 = r;
                                    mUnk_bd6e = 9;
                                }
                                mUnk_bd68 = 1;
                                mUnk_bd69 = 1;
                            }
                        } else {
                            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50028));
                            func_ov013_02100858(func_02097f74(data_020f474c, 17, 0x00d50034));
                            mUnk_bd6f = 7;
                            mUnk_bd60 = 60;
                            mUnk_009c.func_v4(0);
                            if (mUnk_bc64 != 0) {
                                func_ov015_02108c9c();
                            }
                        }
                        break;
                    case 6:
                    case 7:
                        if (mUnk_bd60 != 0) {
                            mUnk_bd60 -= 1;
                        } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                            mUnk_bd68 = 1;
                            mUnk_bd69 = 1;
                            mUnk_bd6e = 10;
                            mUnk_008c.func_v2(0x20);
                        }
                        break;
                }
            }
            break;
        case 8: {
            vu16 d = 0;
            MIi_CpuClear16(d, mUnk_bc58, 4);
            func_ov015_02108da0(mUnk_bc58);
            mUnk_bd6e = 9;
            break;
        }
        case 9:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd69 == 0) {
                    if (mUnk_bc60 != 0) {
                        func_ov013_020fafb4(13);
                    } else {
                        func_ov013_020fafb4(14);
                    }
                }
            }
            break;
        case 10:
            mUnk_009c.func_v4(0);
            mUnk_bd6e = 11;
            break;
        case 11:
            if (mUnk_b600->mUnk_64 == 0) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101a54();
                    func_02029f5c(mUnk_b620, 1);
                    func_ov013_020faeec();
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fc504(s32 b, s32 c) {
    s32 f = 1;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    vu16 z;
    u8 z2;
    u16 *e;
    CursorObjBase *o;
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd78 = func_ov015_02108e5c();
            if (mUnk_bd78 != 0) {
                func_ov013_021004f0(func_02097f74(data_020f474c, 0x11, 0xd50037));
                func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50038));
                func_ov013_02102964(2);
                func_ov013_020fff18(12, mUnk_bd78);
                mUnk_bd69 = 2;
                if (mUnk_bd30 == 0) {
                    mUnk_bd30 = (u16 **) func_020b20e8(mUnk_bd78 * 4);
                }
                if (mUnk_bd58 == 0) {
                    mUnk_bd58 = (u32 *) func_020b20e8(mUnk_bd78 * 4);
                }
                for (i = 0; i < mUnk_bd78; i++) {
                    mUnk_bd58[i] = func_ov015_02108e24(i);
                    e = func_ov015_0210a354(mUnk_bd58[i]);
                    for (j = 0;; j++) {
                        mUnk_6280[i][j] = e[j];
                        if (mUnk_6280[i][j] == 0) {
                            break;
                        }
                    }
                    mUnk_bd30[i] = mUnk_6280[i];
                }
                func_ov013_020fabac(mUnk_bd78, mUnk_bd30);
                mUnk_bd60 = 30;
                mUnk_bd6e = 1;
            } else {
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (--mUnk_bd60 == 0) {
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            func_ov013_020fa848(b, c, mUnk_bd30);
            if (mUnk_bd5c != -1) {
                mUnk_bc60 = mUnk_bd7c + mUnk_bd5c;
                func_ov015_02108ec0(mUnk_bd58[mUnk_bc60]);
                func_0208df44(mUnk_b5e4[(mUnk_bd7c + mUnk_bd5c) % 5], 0, 2, 2, 0, 0);
                mUnk_bd6e = 5;
                mUnk_008c.func_v2(0x23);
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, f, 0, 0);
                mUnk_bd69 = f;
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            }
            break;
        case 5:
            z = 0;
            MIi_CpuClear16(z, mUnk_bc58, 4);
            func_ov015_02108da0(mUnk_bc58);
            mUnk_bd6e = 8;
            break;
        case 8:
            if (mUnk_b5e4[(mUnk_bd7c + mUnk_bd5c) % 5]->mUnk_64 == 0) {
                n = 4;
                if (mUnk_bd78 < 5) {
                    n = mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 9;
            }
            break;
        case 9:
            i = 0;
            k = mUnk_bd7c;
            for (; i < 4; i++) {
                o = mUnk_b5e4[(k + i) % 5];
                if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                    f = 0;
                }
            }
            if (f == 1) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101adc();
                    if (mUnk_bd30 != 0) {
                        func_020b20b0(mUnk_bd30);
                        mUnk_bd30 = 0;
                    }
                    if (mUnk_bd58 != 0) {
                        func_020b20b0(mUnk_bd58);
                        mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(func_02097f74(data_020f474c, 0x11, 0xd50000));
                    func_ov013_020fafb4(14);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0) {
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                n = 4;
                if (mUnk_bd78 < 5) {
                    n = mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            k = 0;
            for (i = 0; i < 4; i++) {
                if (mUnk_b5e4 != 0) {
                    o = mUnk_b5e4[(mUnk_bd7c + i) % 5];
                    if (o != 0) {
                        if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                            f = k;
                        }
                    } else {
                        f = 1;
                    }
                }
            }
            if (f == 1) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101adc();
                    if (mUnk_bd30 != 0) {
                        func_020b20b0(mUnk_bd30);
                        mUnk_bd30 = 0;
                    }
                    if (mUnk_bd58 != 0) {
                        func_020b20b0(mUnk_bd58);
                        mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(func_02097f74(data_020f474c, 0x11, 0xd50000));
                    func_ov013_020faeec();
                }
            }
            break;
        case 18:
            func_ov013_02100858(func_02097f74(data_020f474c, 0x11, 0xd5004a));
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60--;
                } else if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, f, 0, 0);
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd68 = f;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = f;
                    }
                    mUnk_bd6e = 11;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd68 = f;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = f;
                    }
                    mUnk_bd6e = 11;
                }
            }
            break;
    }
    return 0;
}

static inline void func_ov013_020fbebc_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & 0xffffc0ff) | (a << 8);
    if (b) {
        t |= 0x2000;
    }
    reg_G2_WININ = t;
}

static inline void func_ov013_020fbebc_inline2(s32 a, BOOL b) {
    u32 t = (reg_G2_WINOUT & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WINOUT = t;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fbebc(s32 b, s32 c) {
    s32 r;
    func_ov013_02101c38(0x80, 0x6e);
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            if (func_ov015_02108cec()) {
                if (func_ov015_02108d40()) {
                    func_ov013_02102ee8("mainmenu/menu_rnet7.dat", 0x80, 0);
                    mUnk_bd68 = 2;
                    func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd5003c));
                    func_ov013_02102964(2);
                    func_ov013_020fff18(13, 0);
                    mUnk_bd69 = 2;
                    reg_G2_WIN1H = 0x10f0;
                    reg_G2_WIN1V = 0x50c0;
                    func_ov013_020fbebc_inline(0x1d, TRUE);
                    func_ov013_020fbebc_inline2(0x1f, TRUE);
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    func_ov013_02101ff8(0xd5003b, 0x80, 0x6e - mUnk_bd64, 3);
                    mUnk_bd60 = 30;
                    mUnk_bd6e = 1;
                }
            } else {
                mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (mUnk_bd60 == 30) {
                func_ov013_02100648(0);
            }
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r = 0;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (--mUnk_bd60 == 0) {
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov015_02108cec() == 0) {
                mUnk_bd68 = 1;
                mUnk_bd6e = 18;
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                if (func_0208fd3c(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_bd6e = 5;
                    mUnk_008c.func_v2(0x1d);
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mUnk_64 == 0) {
                mUnk_bd6e = 8;
                func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd5003e));
                reg_G2_WIN0H = 0x18e8;
                reg_G2_WIN0V = 0x548f;
                reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
                func_ov013_020fbebc_inline2(0x1f, TRUE);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, -8);
                func_0208ee58(&mUnk_b540, 0x1b, 0x80, 0x7d, 30, 0);
                if (mUnk_b540.mUnk_48[0] != 0) {
                    func_0208f600(mUnk_b540.mUnk_48[0], 90, 0x7d);
                }
                if (mUnk_b540.mUnk_48[1] != 0) {
                    func_0208f600(mUnk_b540.mUnk_48[1], 160, 0x7d);
                }
                func_ov013_02100cc0();
                mUnk_bd80 = -1;
            }
            break;
        case 18:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(func_02097f74(data_020f474c, 0x11, 0xd5004a));
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60--;
                } else if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd68 = 1;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = 1;
                    }
                    mUnk_bd6e = 21;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    mUnk_008c.func_v2(0x20);
                    mUnk_bd68 = 1;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = 1;
                    }
                    mUnk_bd6e = 21;
                }
            }
            break;
        case 8:
            if (mUnk_bd80 == -1) {
                if (func_ov015_02108cec() == 0) {
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                    func_0208e938(&mUnk_b540, 0, 6, 6, 2, 10, 5);
                    mUnk_bd68 = 1;
                    mUnk_bd6e = 18;
                } else {
                    func_ov013_020fac8c();
                }
            } else if (func_0208e8e8(&mUnk_b540) == 0) {
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                if (mUnk_bd80 == 0) {
                    mUnk_bd6e = 9;
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                } else {
                    mUnk_bd6e = 10;
                }
            }
            break;
        case 9:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_020fafb4(15);
            }
            break;
        case 10:
            if (mUnk_b600->mUnk_64 == 0 && func_0208e8e8(&mUnk_b540) == 0) {
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
            }
            break;
        case 11:
        case 21:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_020faeec();
            }
            break;
    }
    return 0;
}

static inline void func_ov013_020fb840_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fb840(s32 b, s32 c) {
    vu16 z;
    s32 i;
    u16 *p;
    Unk020194b0 *g;
    Unk020f18ac *q;
    u32 n;
    func_ov013_02101bc8();
    func_ov013_02101b94();
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bc18.func_ov013_021055fc(1);
            func_ov013_02102ee8(data_ov013_02107ec8, 0x80, 0);
            mUnk_bd68 = 2;
            func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50042));
            func_ov013_02102c84(4);
            func_ov013_020ffc40(0);
            mUnk_bd69 = 2;
            func_ov013_02101c6c();
            func_ov013_02101d70();
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fb840_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_009c.func_v2(0x85);
                    z = 0;
                    MIi_CpuClear16(z, mUnk_bc5c, 4);
                    n = data_020f18ac->mUnk_0010;
                    g = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]];
                    p = &g->mUnk_002;
                    for (i = 0; p[i] != 0; i++) {
                        ((u16 *) mUnk_bc5c)[i] = p[i];
                    }
                    for (i = 0; i < 8; i++) {
                        ((u16 *) ((u8 *) mUnk_bc5c + 24))[7 - i] = n % 10 + 48;
                        n = n / 10;
                    }
                    func_ov015_02108df8(mUnk_bc5c, 4, 1);
                    mUnk_bd60 = 0xe10;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (func_ov015_02108d70()) {
                mUnk_009c.func_v4(0);
                mUnk_bc18.func_ov013_021055fc(7);
                func_ov013_02101878(0xd50015);
                func_02015294(data_020f18ac);
                mUnk_bd6e = 12;
            } else {
                if (--mUnk_bd60 == 0 || !func_ov015_02108cec()) {
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    mUnk_009c.func_v4(0);
                    mUnk_bd6e = 18;
                    mUnk_bd68 = 1;
                    mUnk_bc18.func_ov013_021055fc(8);
                }
            }
            break;
        case 12:
            mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
            func_0201579c(data_020f18ac, mUnk_bd98);
            i = func_02001dd8(data_020f187c, mUnk_bd98, 0x260c, 0, 1);
            switch (i) {
                case 3:
                case 4:
                case 5:
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    func_ov013_020faf54();
                    break;
                default:
                    mUnk_bd6e = 14;
                    break;
            }
            break;
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    func_ov015_02108df8(mUnk_bc5c, 4, 2);
                    mUnk_bd6e = 15;
                    mUnk_bd60 = 0xe10;
                    break;
                case 3:
                case 4:
                case 5:
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 15:
            if (func_ov015_02108d70()) {
                if (mUnk_bc64 != 0) {
                    func_ov015_02108c9c();
                }
                i = func_02001f54(data_020f187c, mUnk_bd98, 0);
                switch (i) {
                    case 3:
                    case 4:
                    case 5:
                        mUnk_009c.func_v4(0);
                        func_ov013_020faf54();
                        break;
                    default:
                        if (mUnk_bd98 != 0) {
                            ::operator delete(mUnk_bd98);
                            mUnk_bd98 = 0;
                        }
                        mUnk_bd60 = 30;
                        mUnk_bd6e = 10;
                        break;
                }
            } else {
                if (--mUnk_bd60 == 0) {
                    mUnk_009c.func_v4(0);
                    if (mUnk_bc64 != 0) {
                        func_ov015_02108c9c();
                    }
                    q = (Unk020f18ac *) ::operator new(0x56e0);
                    if (func_02001f94(data_020f187c, q, 0x260c, 0) == 0) {
                        func_02015730(data_020f18ac, q);
                    }
                    ::operator delete(q);
                    mUnk_bd6e = 18;
                    mUnk_bd68 = 1;
                }
            }
            break;
        case 18:
            if (mUnk_bd68 == 0) {
                func_ov013_02101a1c();
                func_ov013_02102ee8(data_ov013_02107ee0, 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(func_02097f74(data_020f474c, 0x11, 0xd50049));
            func_ov013_02100398(data_ov013_02107060);
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    if (--mUnk_bd60 == 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (func_ov013_020ff9e4(b, c)) {
                        mUnk_008c.func_v2(0x20);
                        func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                        mUnk_bd68 = 1;
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 11;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        mUnk_008c.func_v2(0x20);
                        mUnk_bd68 = 1;
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 11;
                    }
                }
            }
            break;
        case 10:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    if (mUnk_bd60 == 30) {
                        func_ov013_02100398(func_02097f74(data_020f474c, 0x11, 0xd50043));
                    }
                    if (--mUnk_bd60 != 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (func_ov013_020ff9e4(b, c)) {
                        mUnk_008c.func_v2(0x20);
                        func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                        func_02020214(this, 60);
                        func_020201f0(this, 60);
                        func_v85(60);
                        mUnk_bd6e = 21;
                    } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                        mUnk_008c.func_v2(0x20);
                        func_02020214(this, 60);
                        func_020201f0(this, 60);
                        func_v85(60);
                        mUnk_bd6e = 21;
                    }
                }
            }
            break;
        case 11:
            if (mUnk_b600->mUnk_64 == 0 && mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_021019e4();
                func_ov013_020faeec();
            }
            break;
        case 21:
            if (mUnk_b600->mUnk_64 == 0) {
                if (func_02020278(this)) {
                    if (func_0202025c(this)) {
                        return data_020f18fc;
                    }
                }
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fb490(s32 b, s32 c) {
    s32 e = 0;
    vu16 z;
    vu16 y;
    if (mUnk_bc34 != 0) {
        e = mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 16, 16);
            func_ov013_02102ee8("mainmenu/password.dat", 128, 0);
            mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02102c84(5);
            mUnk_bd69 = 2;
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            mUnk_bc34 = new UnkStruct_021048b0(12);
            mUnk_bc38 = (u16 *) func_020b20e8(26);
            z = 0;
            MIi_CpuClear16(z, mUnk_bc38, 26);
            func_ov013_02100b00(mUnk_bc38);
            break;
        case 1:
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5004f));
            func_ov013_020ffaec();
            mUnk_bd6e = 2;
            break;
        case 2:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_bd6e = 4;
                    mUnk_bc34->mUnk_2a = 1;
                }
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                mUnk_bc34->mUnk_2a = 0;
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.func_v2(0x20);
            } else {
                if (e != 0) {
                    mUnk_bc34->mUnk_2a = 0;
                    if (func_ov013_02106fa0(mUnk_bc38, 12)) {
                        func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50050));
                        mUnk_bd6e = 6;
                        mUnk_bd60 = 10;
                    } else {
                        func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50052));
                        mUnk_bd6e = 5;
                    }
                }
                if (mUnk_bc34->mUnk_2b != 0) {
                    func_ov013_02100b00(mUnk_bc38);
                }
            }
            break;
        case 5:
            if (func_ov013_020ff9e4(b, c)) {
                mUnk_bc34->mUnk_2a = 0;
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.func_v2(0x20);
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                y = 0;
                MIi_CpuClear16(y, mUnk_bc38, 26);
                mUnk_bc34->func_ov013_02104df8();
                mUnk_bc34->mUnk_2a = 1;
                func_ov013_02100b00(mUnk_bc38);
                func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5004f));
                mUnk_bd6e = 4;
            }
            break;
        case 6:
            if (--mUnk_bd60 == 0) {
                mUnk_bd68 = 1;
                mUnk_bd6e = 9;
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                func_ov013_020fafb4(17);
            }
            break;
        case 11:
            if (mUnk_b600->mUnk_64 == 0 && mUnk_bd69 == 0) {
                delete mUnk_bc34;
                mUnk_bc34 = 0;
                func_020b20b0(mUnk_bc38);
                mUnk_b678.func_ov013_02106840(1);
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                func_ov013_020fafb4(0);
            }
            break;
    }
    return 0;
}

static inline void func_ov013_020fb2ac_inline(s32 a, BOOL b) {
    u32 t = (reg_G2_WININ & ~0x3f) | a;
    if (b) {
        t |= 0x20;
    }
    reg_G2_WININ = t;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020fb2ac(s32 b, s32 c) {
    if (mUnk_bc34 != 0) {
        mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            func_ov013_020fb2ac_inline(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_b688.func_ov013_02105e08(0);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            if (mUnk_b678.mUnk_04[0]->mUnk_2e9 == 0 && mUnk_b678.mUnk_04[1]->mUnk_2e9 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_b688.func_ov013_02105de4(1);
                    func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d50009));
                    mUnk_009c.func_v2(0x87);
                    mUnk_bd60 = 0;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (++mUnk_bd60 >= 15) {
                if (++mUnk_bd70 == 8) {
                    mUnk_bd6e = 9;
                } else {
                    mUnk_bd60 = 0;
                    mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                }
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_020fafb4(18);
            }
            break;
    }
    return 0;
}

UnkStruct_0201e8d0B *ModeCommu::func_ov013_020faff0(s32 b, s32 c) {
    s32 s;
    if (mUnk_bc34 != 0) {
        mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            mUnk_009c.func_v4(0);
            mUnk_008c.func_v2(0x88);
            mUnk_b678.func_ov013_02106840(8);
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b688.mUnk_00.func_ov013_02105d88(1, 0);
            func_ov013_02100398(func_02097f74(data_020f474c, 17, 0x00d5000b));
            func_02015254(data_020f18ac);
            mUnk_bd60 = 120;
            mUnk_bd6e = 12;
            break;
        case 12:
            if (mUnk_bd60 != 0) {
                mUnk_bd60--;
            } else {
                data_020f4754->mUnk_30 = 0x20;
                mUnk_627c = func_0209accc(7);
                func_02099b40(mUnk_627c, 2);
                func_02099e20(mUnk_627c, 0x012e0016);
                mUnk_bd6e = 13;
                mUnk_bd9c = 0;
                mUnk_bda0 = 0;
            }
            break;
        case 13:
            if (mUnk_bda0 != 0) {
                s = func_02001d0c(data_020f187c);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                mUnk_bd98 = (Unk020f18ac *) ::operator new(0x260c);
                func_0201579c(data_020f18ac, mUnk_bd98);
                s = func_02001dd8(data_020f187c, mUnk_bd98, 0x260c, 0, 0);
                mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 14:
            switch (func_02001d0c(data_020f187c)) {
                case 0:
                    mUnk_627c->mUnk_4d |= 7;
                    if (func_02098a3c(data_020f4754, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    data_020f474c->mUnk_20 = (u32) data_ov013_021074dc;
                    func_ov013_021009ac(func_02097f74(data_020f474c, 17, 0x00d5000d));
                    func_ov013_020fade4(0, 24, 49, 232, 134);
                    mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            data_020f4754->mUnk_30 = 0x20;
            mUnk_627c = func_0209accc(7);
            func_02099b40(mUnk_627c, 2);
            func_02099e20(mUnk_627c, 0x012e001e);
            mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    func_02098b48(&mUnk_6210);
    return 0;
}

void ModeCommu::func_ov013_020fafb4(u8 a) {
    mUnk_bd6d = mUnk_bd6c;
    mUnk_bd6c = a;
    mUnk_bd6e = 0;
    mUnk_bd5c = -1;
    mUnk_bd60 = 0;
    mUnk_bd62 = 0;
}

void ModeCommu::func_ov013_020faf98(u8 a) {
    func_ov013_020fafb4(9);
    mUnk_bd74 = a;
}

void ModeCommu::func_ov013_020faf54() {
    if (mUnk_bd98 != 0) {
        ::operator delete(mUnk_bd98);
        mUnk_bd98 = 0;
    }
    func_02020214(this, 60);
    func_020201f0(this, 60);
    func_v85(60);
    func_ov013_020fafb4(10);
}

void ModeCommu::func_ov013_020faeec() {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    func_ov013_020fafb4(0);
    func_ov013_020fa420(0x001d101a, 20);
    mUnk_b678.func_ov013_02106840(1);
}

void ModeCommu::func_ov013_020faeac() {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff);
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 31, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
}

void ModeCommu::func_ov013_020fade4(s32 a, s32 b, s32 c, s32 d, s32 e) {
    reg_G2_WIN0H = ((b << 8) & 0xff00) | (d & 0xff);
    reg_G2_WIN0V = ((c << 8) & 0xff00) | (e & 0xff);
    reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
    u32 t = (reg_G2_WINOUT & ~0x3f) | 0x1d;
    t |= 0x20;
    reg_G2_WINOUT = t;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 31, -8);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
    if (a != 0) {
        func_0208ee58(&mUnk_b540, 26, 128, 104, 30, 0);
        mUnk_bd80 = -1;
    }
}

s32 ModeCommu::func_ov013_020fac8c() {
    s32 r;
    if (func_0208e8bc(&mUnk_b540) && (mUnk_bd80 == -1)) {
        r = -1;
        if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
            r = func_0208ea70(&mUnk_b540, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
        } else if (data_020e50e0 == 1 && mUnk_b540.mUnk_6c == 0) {
            if (func_02001af4(&data_020f1878->mUnk_1c) & 1) {
                if (func_0208eac8(&mUnk_b540, 14) != -1) {
                    r = 14;
                } else {
                    r = 35;
                }
            } else if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                if (func_0208eac8(&mUnk_b540, 15) != -1) {
                    r = 15;
                } else {
                    r = 36;
                }
            }
        }
        switch (r) {
            case 14:
            case 35:
                mUnk_008c.func_v2(33);
                func_0208e938(&mUnk_b540, (s8) (u8) r, 6, 6, 2, 10, 5);
                mUnk_bd80 = 0;
                return 1;
            case 15:
            case 36:
                mUnk_008c.func_v2(32);
                func_0208e938(&mUnk_b540, (s8) (u8) r, 6, 6, 2, 10, 5);
                mUnk_bd80 = 1;
                return 1;
        }
    }
    return 0;
}

void ModeCommu::func_ov013_020fabac(s32 b, u16 **c) {
    s32 i;
    s32 n = 4;
    s32 z;
    s32 y;
    func_ov013_0210214c();
    if ((u32) b < 5) {
        n = b;
        func_0208dc04(&mUnk_b648, 0, 0);
        mUnk_b648.func_v1(1);
    } else {
        func_0208dc04(&mUnk_b648, b - 4, 0);
    }
    z = 0;
    y = 0;
    for (i = 0; i < n; i++) {
        func_ov013_0210153c(i, c[i]);
        func_0208e140(mUnk_b5e4[i], 116, (s16) (i * 28 - 68));
        func_0208e468(mUnk_b5e4[i], 116, (s16) (i * 28 + 44), z, 8);
        func_0208e020(mUnk_b5e4[i], y);
    }
    for (; i < 5; i++) {
        func_0208e140(mUnk_b5e4[i], 116, -68);
        func_0208e020(mUnk_b5e4[i], 0);
    }
    mUnk_bd7c = 0;
    mUnk_bd7d = 0;
}

void ModeCommu::func_ov013_020fa848(s32 b, s32 c, u16 **d) {
    s32 e = 1;
    s32 i;
    s32 f;
    s32 g;
    s32 h;
    s32 z;
    s32 y;
    func_0208dc20(&mUnk_b648, b, c);
    if (mUnk_bd7d == 1) {
        for (i = 0; i < 5; i++) {
            if (mUnk_b5e4[i]->mUnk_7c != 0 || mUnk_b5e4[i]->mUnk_7b != 0) {
                e = 0;
            }
        }
        if (e == 1) {
            mUnk_bd7d = 0;
        }
    }
    if (mUnk_bd7d != 0) {
        return;
    }
    e = (u8) mUnk_b648.mUnk_15;
    f = mUnk_bd7c;
    if (e != f) {
        h = (f + 4) % 5;
        if ((u32) f < (u32) e) {
            if (e - f > 1) {
                mUnk_bd7c = e - 1;
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    func_ov013_0210153c((mUnk_bd7c + i) % 5, d[mUnk_bd7c + i]);
                    func_0208e020(mUnk_b5e4[(mUnk_bd7c + i) % 5], z);
                    g = func_02029ef4(mUnk_b5e4[0]);
                    func_0208e140(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, i * 28 + 44);
                    g = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44, y, 8);
                }
            } else {
                g = func_02029ef4(mUnk_b5e4[0]);
                func_0208e140(mUnk_b5e4[h], (s16) g, 156);
                func_ov013_0210153c(h, d[mUnk_bd7c + 4]);
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    g = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44, z, 8);
                    func_0208e020(mUnk_b5e4[(mUnk_bd7c + i) % 5], y);
                }
            }
            mUnk_bd7c++;
        } else {
            if (f - e > 1) {
                mUnk_bd7c = e;
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    func_ov013_0210153c((mUnk_bd7c + i) % 5, d[mUnk_bd7c + i]);
                    func_0208e020(mUnk_b5e4[(mUnk_bd7c + i) % 5], z);
                    g = func_02029ef4(mUnk_b5e4[0]);
                    func_0208e140(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44);
                    g = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, i * 28 + 44, y, 8);
                }
            } else {
                g = func_02029ef4(mUnk_b5e4[0]);
                func_0208e140(mUnk_b5e4[h], (s16) g, 16);
                func_ov013_0210153c(h, d[mUnk_bd7c - 1]);
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    g = func_02029ef4(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, ((i + 1) % 5) * 28 + 44, z, 8);
                    func_0208e020(mUnk_b5e4[(mUnk_bd7c + i) % 5], y);
                }
                mUnk_bd7c--;
            }
        }
        mUnk_bd7d = 1;
        if (mUnk_b648.mUnk_18 != 0) {
            mUnk_008c.func_v2(0x25);
        }
    } else {
        mUnk_bd5c = func_ov013_020ffa38(b, c);
    }
}

void ModeCommu::func_ov013_020fa788(s32 b) {
    if (mUnk_b62c == 0) {
        mUnk_b62c = new SubTextureObj();
    }
    if (mUnk_b62c->mUnk_54 != 0) {
        func_0208ddd4(mUnk_b62c);
    }
    if (b < 0 || b >= 7) {
        func_02029f5c(mUnk_b62c, 1);
        return;
    }
    func_0208dea0(mUnk_b62c,
                  (const char *) *OFFSET_PTR(u32, data_020f1898->mUnk_08,
                                             *OFFSET_PTR(u16, OFFSET_PTR(u8, data_020f18ac, b * 0x56c), 0x74) * 20),
                  data_ov013_0210711c, 1);
    func_02029eb4(mUnk_b62c);
    func_02029f5c(mUnk_b62c, 0);
    func_02029ee4(mUnk_b62c, 1);
}

void ModeCommu::func_ov013_020fa758() {
    if (mUnk_b62c != 0) {
        func_02029f10(mUnk_b62c, (0xcb - mUnk_bd66) & 0x1ff, 0x4f);
    }
}

void ModeCommu::func_ov013_020fa704(s32 a) {
    switch (a) {
        case 0:
            mUnk_bc3c = 1;
            break;
        case 1:
            mUnk_bc3c = 2;
            break;
        case 2:
            mUnk_bc3c = 3;
            break;
        case 3:
            if (mUnk_bc3c == 3) {
                mUnk_bc3c = 4;
            } else {
                mUnk_bc3c = 6;
            }
            break;
        case 4:
            mUnk_bc3c = 5;
            break;
    }
}

inline SubTextureObj::SubTextureObj() : Obj(0x60) {
    mUnk_54 = 0;
    mUnk_58 = 0x6400;
    mUnk_4c = func_020b20e8(0x6400);
}

s32 ModeCommu::func_ov013_020fa61c() {
    s32 r = 1;
    u32 b;
    s32 c;
    u32 d;
    s32 e;
    u32 t[4];
    s64 f;
    s64 g;
    func_020152dc(data_020f18ac, (s32 *) &b, &c, (s32 *) &d, &e);
    if (func_020cf3b4(t) == 0) {
        f = d;
        g = t[2];
        if (b > t[0]) {
            return 1;
        }
        if (b != t[0]) {
            u32 h = b + 3 >> 2;
            u32 k = t[0] + 3 >> 2;
            f += h * 366 + (b - h) * 365;
            g += k * 366 + (t[0] - k) * 365;
        }
        f += func_ov013_020fa5d0(b, 1, c);
        g += func_ov013_020fa5d0(t[0], 1, t[1]);
        g -= f;
        if (g > 998) {
            r = 999;
        } else if (g > 0) {
            r += g;
        }
    }
    return r;
}

s32 ModeCommu::func_ov013_020fa5d0(s32 a, s32 b, s32 c) {
    s32 r = 0;
    for (; b < c; b++) {
        if (b == 2) {
            if (func_ov013_020fa598(a)) {
                r += 29;
            } else {
                r += 28;
            }
        } else if (b == 4 || b == 6 || b == 9 || b == 11) {
            r += 30;
        } else {
            r += 31;
        }
    }
    return r;
}

s32 ModeCommu::func_ov013_020fa598(s32 a) {
    if ((a & 3) == 0) {
        if (a % 100 == 0) {
            if (a % 400 == 0) {
                return 1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

s32 ModeCommu::func_ov013_020fa55c(u8 *a) {
    char b[16];
    s32 r;
    u32 i;
    func_020d59ac(b, func_020d579c((char *) a, 48));
    i = r = 0;
    for (; i < 10; i++) {
        s32 c = b[i];
        if (c < 48 || c > 57) {
            break;
        }
        r = r * 10 + (c - 48);
    }
    return r - 1;
}

void ModeCommu::func_ov013_020fa500(Unk020fa500B *a) {
    Unk020b4f84 b;
    u8 *c = (u8 *) a + a->mUnk_10;
    u32 d = a->mUnk_14;
    Unk020982c0B *e = (Unk020982c0B *) ((u8 *) a + a->mUnk_18);
    s32 i;
    u16 *h;
    func_020b5124(&b);
    func_020b5148(&b, c, d);
    h = func_02098350(data_020f474c, e, *(s32 *) (func_020b4fb0(&b, data_ov013_02107ea0) + 0x50));
    for (i = 0;; i++) {
        mUnk_bc66[i] = h[i];
        if (mUnk_bc66[i] == 0) {
            break;
        }
    }
}

void ModeCommu::func_ov013_020fa440() {
    u16 b[10];
    u32 c;
    u32 d;
    s32 i;
    s32 j;
    Unk020194b0 *g = &data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]];
    u16 *p = &g->mUnk_002;
    __clear(b, 20);
    func_020016e0(data_020f18ac->mUnk_0010, &c, &d);
    for (i = 3; i >= 0; i--) {
        b[i] = c % 10 + 48;
        c = c / 10;
    }
    b[4] = 44;
    for (j = 3; j >= 0; j--) {
        b[j + 5] = d % 10 + 48;
        d = d / 10;
    }
    Unk0210922c e = data_ov013_0210702c;
    e.mUnk_04 = b;
    e.mUnk_08 = p;
    func_ov015_0210922c(&e, (u32) mUnk_bc54);
}

void ModeCommu::func_ov013_020fa420(s32 a, s32 b) {
    if (mUnk_bd84 != a) {
        mUnk_bd88 = a;
        mUnk_bd8c = b;
    }
}
