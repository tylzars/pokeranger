#include "main/code_02077398.h"
#include "main/code_0207e270.h"
#include "main/code_02001af4.h"
#include "main/code_0208fcd0.h"
#include "main/code_0207b554.h"
#include "main/code_020b6714.h"
#include "main/code_0208cca4.h"
#include "main/code_02073eb8.h"
#include "main/code_02065c30.h"
#include "main/code_0202025c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b44a0.h"
#include "main/code_0208e6f4.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "main/code_0201d5a8.h"
#include "main/code_0207018c.h"
#include "main/code_020701e4.h"
#include "main/code_0208fbf8.h"
#include "main/code_02065b34.h"
#include "main/code_02065d68.h"
#include "main/code_020295fc.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"
#include "main/code_020346f0.h"
#include "main/code_0201d5c4.h"
#include "main/code_0201a3d8.h"
#include "main/code_020200cc.h"
#include "main/code_020834ec.h"
#include "main/code_02096610.h"
#include "main/code_02090c28.h"
#include "main/code_020756c4.h"
#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_0207dae0.h"
#include "main/code_0202a088.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_0202c2e0.h"
#include "main/code_0208e818.h"
#include "main/code_02006e80.h"
#include "main/code_02019218.h"
#include "main/code_0207f60c.h"
#include "main/code_0208e8bc.h"
#include "main/code_0208ea70.h"
#include "main/code_020d93b4.h"
#include "main/code_0208cc4c.h"
#include "main/code_020701d0.h"
#include "main/code_02097f74.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "main/code_02096524.h"
#include "main/code_020965c8.h"
#include "main/code_020b46d8.h"
#include "main/code_02096af4.h"
#include "registers.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0207e0a4.h"
#include "main/code_02070808.h"
#include "main/code_02079d88.h"
#include "main/code_02078df0.h"
#include "main/code_020878ac.h"
#include "main/code_0202a140.h"
#include "main/code_0207c73c.h"
#include "main/code_0208e140.h"
#include "main/code_0208f8c8.h"
#include "main/code_0207932c.h"
#include "main/code_020717f8.h"
#include "main/code_020901d4.h"
#include "main/code_02096594.h"
#include "main/code_020964f8.h"
#include "code_020c5034.h"
#include "main/code_0207208c.h"
#include "main/code_0207b038.h"
#include "main/code_02090248.h"
#include "main/code_0207acdc.h"
#include "main/code_0209026c.h"
#include "main/code_0207890c.h"
#include "main/code_02003260.h"
#include "main/code_020b20b0.h"
#include "main/code_02019208.h"
#include "cpu_copy_fill_2.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_02001afc.h"
#include "main/code_02090068.h"
#include "code_020c4954.h"
#include "main/code_0206b4ac.h"
#include "main/code_02029ab4.h"
#include "main/code_02029e84.h"
#include "main/code_0202a074.h"
#include "main/code_02020470.h"
#include "main/code_02019288.h"
#include "main/code_0208e938.h"
#include "main/code_0208ea0c.h"
#include "main/code_0202b61c.h"
#include "main/code_02075fcc.h"
#include "main/code_020194b0.h"
#include "main/code_0206facc.h"
#include "main/code_02047c6c.h"

#pragma thumb on

static inline u32 func_0207e270_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_0207e270_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207e270_inline3() {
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
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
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
            if (func_0207e270_inline2(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::vfunc_3() {
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
    reg_G2_BG1OFS = 0;
    func_020b6714(data_020f5008, 87, 1);
}

void MenuFile::vfunc_2() {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b6674(data_020f5008, 39, 1, 3, 1);
    func_020b6618(data_020f5008, 74, 1, 0, 1, 4);
    func_020b45b8(&f, "menubg/menu_zukan3.dat");
    if (mUnk_6fb8 == 0) {
        mUnk_6fb8 = func_020b20e8(func_0207e270_inline(&f, m));
    }
    func_020b44a0(&f, mUnk_6fb8, 0);
    DC_FlushRange(mUnk_6fb8, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fb8, func_020b4554(&f));
    q = func_020b4fb0(&u, "menu_zukan3Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fec, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_6fec, OFFSET_PTR(void, this, 0x47b4));
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fec, 2, 0x2c00, 32, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_6fec, (Unk0202ba08B *) q, 2, 0, 0);
    func_020b6714(data_020f5008, 87, 3);
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 MenuFile::func_v9(s32 a, s32 b) {
    Unk020ea5c4 *p = &data_020ea5c4[mUnk_8188];
    s32 i;
    if (p != 0) {
        for (i = 0; i < p->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_6d != 0) {
                if (mUnk_0014.mUnk_22 != 0) {
                    return 0;
                }
                if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
                    if (func_0208fd3c(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), a, b) != 0) {
                        return i;
                    }
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
                    mUnk_0014.mUnk_22 = 1;
                    return 0;
                } else if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

s32 MenuFile::func_v5() {
    return func_0202025c(this);
}

void MenuFile::func_v4() {
    func_0208cca4(this, 1, 1, 10, 0);
    func_02065ccc(data_020f458c, 16);
}

s32 MenuFile::func_v2() {
    func_0208e6f4(&mUnk_7168);
    func_0207e20c();
    switch (mUnk_81a9) {
        case 0:
            func_02065c30(data_020f458c, 16);
            func_02079d88();
            func_0207b038();
            func_0207acdc();
            func_0208cc78((MenuClearChecker *) this, 10);
            mUnk_81a9 = 4;
            break;
        case 4:
            func_0207a074();
            func_02078cdc();
            func_0207b554();
            func_02078b74();
            func_0207da4c();
            if (mUnk_81ad == 1) {
                if (func_v5() != 0) {
                    mUnk_0014.mUnk_08 = 24;
                    mUnk_0014.mUnk_0a = -32;
                    return 3;
                }
            }
            break;
    }
    return 10;
}

MenuFile::~MenuFile() {
    s32 i;
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    for (i = 0; i < 3; i++) {
        CursorObjBase *p = mUnk_707c[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_707c[i] = 0;
        }
    }
    for (i = 0; i < 7; i++) {
        if (mUnk_7128[i] != 0) {
            if (mUnk_7128[i] != 0) {
                mUnk_7128[i]->vfunc_04();
            }
            mUnk_7128[i] = 0;
        }
    }
    for (i = 15; i >= 0; i--) {
        if (mUnk_7088[i] != 0) {
            if (mUnk_7088[i] != 0) {
                ((Obj *) mUnk_7088[i])->vfunc_04();
            }
            mUnk_7088[i] = 0;
        }
    }
    for (i = 13; i >= 0; i--) {
        if (mUnk_70c8[i] != 0) {
            if (mUnk_70c8[i] != 0) {
                mUnk_70c8[i]->vfunc_04();
            }
            mUnk_70c8[i] = 0;
        }
    }
    for (i = 9; i >= 0; i--) {
        if (mUnk_7100[i] != 0) {
            if (mUnk_7100[i] != 0) {
                mUnk_7100[i]->vfunc_04();
            }
            mUnk_7100[i] = 0;
        }
    }
    UnkStruct_0208fbf8 *q = mUnk_7fc0;
    if (q != 0) {
        if (q != 0) {
            q->~UnkStruct_0208fbf8();
            ::operator delete(q);
        }
        mUnk_7fc0 = 0;
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_7144[i] != 0) {
            if (mUnk_7144[i] != 0) {
                mUnk_7144[i]->vfunc_04();
            }
            mUnk_7144[i] = 0;
        }
    }
    if (mUnk_7064 != 0) {
        func_020b20b0(mUnk_7064);
    }
    if (mUnk_7074 != 0) {
        func_020b20b0(mUnk_7074);
    }
    if (mUnk_7068 != 0) {
        func_020b20b0(mUnk_7068);
    }
    if (mUnk_706c != 0) {
        func_020b20b0(mUnk_706c);
    }
    if (mUnk_7070 != 0) {
        func_020b20b0(mUnk_7070);
    }
    if (mUnk_7078 != 0) {
        func_020b20b0(mUnk_7078);
    }
    if (mUnk_6fb4 != 0) {
        func_020b20b0(mUnk_6fb4);
    }
    if (mUnk_6fb8 != 0) {
        func_020b20b0(mUnk_6fb8);
    }
    if (mUnk_6fbc != 0) {
        func_020b20b0(mUnk_6fbc);
    }
    if (mUnk_6fc0 != 0) {
        func_020b20b0(mUnk_6fc0);
    }
    func_0201d5a8(*this);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
    func_020b6714(data_020f5008, 86, 1);
    func_020b66c8(data_020f5008, 97, 0, 0);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    ((ModeMgr *) data_020f18c8)->func_0201e7f8(0, 1);
    func_02065b6c((s32) data_020f458c, 16, 2);
    func_02065d68(data_020f458c, 16, 8, 7, 127);
}

MenuFile::MenuFile(const Unk020737c8D &a)
    : MenuBase(a), mUnk_6fb4(0), mUnk_6fb8(0), mUnk_6fbc(0), mUnk_6fc0(0), mUnk_6fc4(0), mUnk_6fec(0), mUnk_7014(0),
      mUnk_703c(0) {
    Unk020b4f84 u;
    FSFile f;
    u8 *q;
    s32 m = 1;
    s32 i;
    mUnk_7fc0 = 0;
    mUnk_7fc4 = 0;
    mUnk_7fc6 = 0;
    mUnk_7fc8 = 60;
    mUnk_8178 = 1;
    mUnk_817c = 46;
    mUnk_8180 = 1;
    mUnk_8184 = 1;
    mUnk_8188 = 0;
    mUnk_818c = 1;
    mUnk_8190 = 0;
    mUnk_8194 = 0;
    mUnk_8198 = -1;
    mUnk_819c = -1;
    mUnk_81a0 = 0;
    mUnk_81a2 = 0;
    mUnk_81a4 = 0;
    mUnk_81a5 = 0;
    mUnk_81a6 = 0;
    mUnk_81a7 = 0;
    mUnk_81a8 = 2;
    mUnk_81a9 = 0;
    mUnk_81aa = 0;
    mUnk_81ab = 0;
    mUnk_81ac = 0;
    mUnk_81ad = 0;
    mUnk_81ae = 0;
    mUnk_81af = 1;
    mUnk_81b0 = 0;
    func_020b5124(&u);
    func_020cbe2c(&f);
    mUnk_8178 = data_020f4724->mUnk_2d4;
    mUnk_817c = data_020f4724->mUnk_2d8;
    func_02083c0c(&mUnk_7150, 10);
    func_0207a9a0();
    func_020200cc(this, 31);
    func_020b45b8(&f, data_020eb2a0);
    mUnk_6fc0 = func_020b20e8(func_0207e270_inline(&f, m));
    func_020b44a0(&f, mUnk_6fc0, 0);
    DC_FlushRange(mUnk_6fc0, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fc0, func_020b4554(&f));
    q = func_020b4fb0(&u, data_020eb2b8);
    func_0202b6f4(OFFSET_PTR(Unk0202ba08, this, 0x703c), 0x400);
    func_0202b688(OFFSET_PTR(Unk0202ba08, this, 0x703c), OFFSET_PTR(void, this, 0x57b4));
    func_0202b5c8(OFFSET_PTR(Unk0202ba08, this, 0x703c), 4, 0x4000, 32, 0x400);
    func_0202b708(OFFSET_PTR(Unk0202ba08, this, 0x703c), (Unk0202ba08B *) q, 4, 0, 0);
    mUnk_6fbc = 0;
    func_02079dd8();
    func_020b45b8(&f, data_020eb218);
    mUnk_7078 = func_020b20e8(func_0207e270_inline(&f, m));
    func_020b44a0(&f, mUnk_7078, 0);
    DC_FlushRange(mUnk_7078, func_020b4554(&f));
    func_020b5148(&u, mUnk_7078, func_020b4554(&f));
    q = func_020b4f84(&u, 0);
    mUnk_7144[0] = new (::operator new(0x4c)) Obj(32);
    func_0202a088(mUnk_7144[0], (s32) q, 4, 1);
    func_02029f5c(mUnk_7144[0], 1);
    for (i = 1; i < 3; i++) {
        mUnk_7144[i] = new (::operator new(0x4c)) Obj(*mUnk_7144[0]);
        func_02029f5c(mUnk_7144[i], 1);
    }
    func_02078ac0();
    func_020789b4();
    func_02078b74();
    func_0201d5e0(*this, 2);
    func_0208e818(&mUnk_7168, data_020eaa10[28]);
    func_02029f10(OFFSET_PTR(Obj, this, 0x7f68), 24, -32);
    mUnk_7168.mUnk_0e50 = 4;
    mUnk_7168.mUnk_0e52 = 0;
    func_02029f5c(OFFSET_PTR(Obj, this, 0x7f68), 0);
    mUnk_7168.mUnk_0e4c = 3;
    func_0207dae0();
    ((ModeMgr *) data_020f18c8)->func_0201e7f8(0, 0);
    func_0201a3d8(data_020f18b0, 0x1100000f, 1);
    func_02065b6c((s32) data_020f458c, 16, 2);
    func_02065d68(data_020f458c, 16, 18, 3, 127);
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 func_0207efd0(MenuPokemonBase *a, u16 b, u16 c) {
    if (func_0208e8bc(&a->mUnk_50d8) != 0) {
        u8 r;
        if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
            r = func_0208ea70(&a->mUnk_50d8, b, c);
            if (r != 0) {
                return r;
            }
        }
        if (data_020e50e0 == 1) {
            if (a->mUnk_50d8.mUnk_6c == 0) {
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 1) != 0) {
                    return 14;
                }
                if ((func_02001af4(&data_020f1878->mUnk_1c) & 2) != 0) {
                    return 15;
                }
            }
        }
    }
    return -1;
}

enum Unk0207e270E { Unk0207e270E_0 };

static inline Unk020f4734B *func_0207e270_inline6(Unk0207e270E n) {
    return &data_020f4734->mUnk_04[n];
}

void MenuYakumono::func_v31() {
    Unk020b4f84 u;
    FSFile f;
    Unk0207e270B v;
    u8 w[4];
    u8 *q;
    s32 m = 1;
    s32 i;
    s32 j;
    s32 e;
    u8 x;
    u8 y;
    func_020b5124(&u);
    func_020cbe2c(&f);
    v = *(Unk0207e270B *) data_020de488;
    __clear(w, 4);
    i = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            x = func_0207e270_inline6(*OFFSET_PTR(Unk0207e270E, this, 0x20))->mUnk_20[i].mUnk_04[j].mUnk_00;
            y = func_0207e270_inline6(*OFFSET_PTR(Unk0207e270E, this, 0x20))->mUnk_20[i].mUnk_04[j].mUnk_01;
            if (x != 0) {
                for (s32 k = 0; k < 4; k++) {
                    if (v.mUnk_00[k] == 50) {
                        v.mUnk_00[k] = x;
                        w[k] = y;
                        break;
                    } else if (v.mUnk_00[k] == x) {
                        if (w[k] > y) {
                            w[k] = y;
                        }
                        break;
                    }
                }
            }
        }
    }
    if (mUnk_5fc0 == 0) {
        func_020b45b8(&f, data_020eb218);
        mUnk_5fc0 = func_020b20e8(func_0207e270_inline(&f, m));
        func_020b44a0(&f, mUnk_5fc0, 0);
        DC_FlushRange(mUnk_5fc0, func_020b4554(&f));
        func_020b5148(&u, mUnk_5fc0, func_020b4554(&f));
        q = func_020b4f84(&u, 0);
        mUnk_5fc4[0] = new (::operator new(0x4c)) Obj(32);
        func_0202a088(mUnk_5fc4[0], (s32) q, 4, 1);
        func_02029eb4(mUnk_5fc4[0]);
        for (i = 1; i < 12; i++) {
            mUnk_5fc4[i] = new (::operator new(0x4c)) Obj(*mUnk_5fc4[0]);
        }
    }
    for (i = 0; i < 4; i++) {
        e = func_0208cc4c(this, v.mUnk_00[i]);
        for (j = 0; j < 3; j++) {
            if (e != -1 && v.mUnk_00[i] != 50 && j < w[i]) {
                func_02029f10(mUnk_5fc4[j + i * 3], j * 30 + 154, 95);
                func_0202a148(mUnk_5fc4[j + i * 3], e);
                func_02029f5c(mUnk_5fc4[j + i * 3], 0);
            } else {
                func_02029f5c(mUnk_5fc4[j + i * 3], 1);
            }
        }
    }
    if (func_0207e270_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuYakumono::func_v32() {
    func_02070208(data_020f4724, *OFFSET_PTR(s32, this, 0x20), 0);
}

void MenuYakumono::func_v30() {
    s32 i;
    s32 e;
    Unk0207e270A v;
    for (i = 0; i < 3; i++) {
        if (mUnk_5fc4[i] != 0) {
            func_02029f10(mUnk_5fc4[i], i * 30 + 154, 95);
        }
    }
    e = func_02083bac(&mUnk_514c, *OFFSET_PTR(s32, this, 0x20));
    if (e != -1) {
        v = (*OFFSET_PTR(Unk0207e270A *, this, 0x5154))[e];
        func_020701d0(data_020f4724, (v.mUnk_00[2] + 63) & 0x1ff, v.mUnk_00[3] + 106);
    } else {
        func_020701d0(data_020f4724, 63, 106);
    }
}

static inline void func_0207e270_inline4(s32 c, u16 e, s32 d) {
    func_020b6674(data_020f5008, 111, c, d, e);
}

static inline Unk0207e270C *func_0207e270_inline5(s32 n) {
    return &(*OFFSET_PTR(Unk0207e270C *, data_020f44bc, 0x6f38))[n];
}

void MenuYakumono::func_v29() {
    Unk020f4fd0 *g;
    u32 *w;
    u16 v;
    u16 *t;
    u32 *x;
    Unk0207e270C *p = func_0207e270_inline5(*OFFSET_PTR(s32, this, 0x14));
    func_02096610(&mUnk_2804, 15, 2, OFFSET_PTR(u32, this, 0x12c4));
    g = func_0207e270_inline3();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    t = func_02097f74(data_020f474c, 5, p->mUnk_04);
    func_020965f8(&mUnk_2804, 2, 0);
    func_020965e8(&mUnk_2804, 0, 3);
    func_02096524(&mUnk_2804);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    func_0207e270_inline4((s32) w, v, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x20);
    x = (u32 *) ((u32) this + 0x12c4);
    func_02096610(&mUnk_2804, 28, 5, x + 0xf0);
    g = func_0207e270_inline3();
    func_02096468(&mUnk_2804, g->mUnk_00);
    func_02096608(&mUnk_2804, 2, 3, 1);
    mUnk_2804.mUnk_00 &= ~2;
    func_020965f8(&mUnk_2804, 2, 3);
    func_020965e8(&mUnk_2804, 0, 5);
    func_02096524(&mUnk_2804);
    Unk0207e270E n = *OFFSET_PTR(Unk0207e270E, this, 0x20);
    t = func_02097f74(data_020f474c, 2, data_020f4734->mUnk_04[n].mUnk_1c);
    func_020965c8(&mUnk_2804, t);
    DC_FlushRange(mUnk_2804.mUnk_04, mUnk_2804.mUnk_08);
    w = mUnk_2804.mUnk_04;
    v = mUnk_2804.mUnk_08;
    func_0207e270_inline4((s32) w, v, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_5060)) + 0x3e0);
}
#pragma thumb off

#pragma thumb on

s32 MenuFile::func_0207e0a4() {
    if (func_02001af8(&data_020f1878->mUnk_1c) & 0x40) {
        if (mUnk_81a4 != 0) {
            return 5;
        }
        if (mUnk_81a0 != 0) {
            return 3;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x80) {
        if (mUnk_81a4 < 6) {
            return 5;
        }
        if (mUnk_81a0 + 7 < mUnk_81a2) {
            return 4;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x20) {
        if (mUnk_81a0 != 0) {
            return 7;
        }
    } else if (func_02001af8(&data_020f1878->mUnk_1c) & 0x10) {
        if (mUnk_81a0 + 7 < mUnk_81a2) {
            return 6;
        }
    }
    return -1;
}

s32 MenuFile::func_0207e15c() {
    u16 a = data_020f1878->mUnk_1c.mUnk_02;
    u16 b = data_020f1878->mUnk_1c.mUnk_04;
    s32 i;
    if ((mUnk_81b0 == 0 && (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000)) ||
        (mUnk_81b0 != 0 && (func_02001af8(&data_020f1878->mUnk_1c) & 0x4000))) {
        for (i = 0; i < 2; i++) {
            if (func_0208fd3c(mUnk_707c[i], a, b)) {
                mUnk_81b0 = 1;
                return i;
            }
        }
        mUnk_81b0 = 0;
    }
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) && func_0208fd3c(mUnk_707c[2], a, b)) {
        return 2;
    }
    return -1;
}

void MenuFile::func_0207e20c() {
    u16 a = func_02001af8(&data_020f1878->mUnk_1c) & 0x40f0;
    if (mUnk_7fc4 != a) {
        mUnk_7fc6 = a;
        mUnk_7fc8 = 60;
    } else {
        mUnk_7fc8--;
        if (mUnk_7fc8 == 0) {
            mUnk_7fc6 = a;
            mUnk_7fc8 = 3;
        } else {
            mUnk_7fc6 = 0;
        }
    }
    mUnk_7fc4 = a;
}
#pragma thumb off

#pragma thumb on

static inline s32 func_0207dae0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0207dae0_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void MenuFile::func_0207dae0() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    s32 t;
    s32 i;
    Unk0207e554D *q;
    CursorObjBase *a;
    func_020b5124(&u);
    func_020cbe2c(&f);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    func_020b66c8(data_020f5008, 96, 0, 4);
    func_020b45b8(&f, data_020eb1d8);
    mUnk_6fb4 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_6fb4, 0);
    DC_FlushRange(mUnk_6fb4, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fb4, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb1f0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fc4, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6fc4, &mUnk_3fb4);
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fc4, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6fc4, b, 1, 0, 0);
    func_020b6714(data_020f5008, 86, 1);
    func_0201d5c4(&(BgHandle &) *this);
    func_020b45b8(&f, data_020eb200);
    mUnk_706c = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_706c, 0);
    DC_FlushRange(mUnk_706c, func_020b4554(&f));
    func_020b5148(&u, mUnk_706c, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_70c8[0] = new Obj(0x2800);
    func_0202a088(mUnk_70c8[0], t, 1, 1);
    func_02029f10(mUnk_70c8[0], 0, 200);
    func_02029ee4(mUnk_70c8[0], 1);
    func_020b45b8(&f, data_020eb218);
    mUnk_7070 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7070, 0);
    DC_FlushRange(mUnk_7070, func_020b4554(&f));
    func_020b5148(&u, mUnk_7070, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_7100[0] = new Obj(0x2800);
    func_0202a088(mUnk_7100[0], t, 4, 1);
    func_02029f10(mUnk_7100[0], 0, 200);
    func_02029ee4(mUnk_7100[0], 1);
    func_02029f5c(mUnk_7100[0], 0);
    func_020b45b8(&f, data_020eb230);
    mUnk_7068 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7068, 0);
    DC_FlushRange(mUnk_7068, func_020b4554(&f));
    func_020b5148(&u, mUnk_7068, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    q = (Unk0207e554D *) ::operator new(0x88);
    if (q != 0) {
        q->mUnk_00 = data_020e88e4;
        func_0208e640(OFFSET_PTR(CursorObjBase, q, 4), 1, 0, 0, 0x40, 0x1c, 0x800);
        q->mUnk_84 = 0;
    }
    mUnk_7088[0] = q;
    func_0208e2a8(mUnk_7088[0], t, 7);
    func_0208e2fc(mUnk_7088[0], 0, 200);
    i = 1;
    ((u8 *) mUnk_7088[0])[0x6d] = 1;
    for (; i < 16; i++) {
        if (i < 14) {
            mUnk_70c8[i] = new Obj(*mUnk_70c8[0]);
            func_02029f10(mUnk_70c8[i], 0, 200);
            func_0202a148(mUnk_70c8[i], i);
        }
        if (i < 11 && i > 1) {
            mUnk_7100[i - 1] = new Obj(*mUnk_7100[0]);
            func_02029f10(mUnk_7100[i - 1], 0, 200);
            func_0202a148(mUnk_7100[i - 1], i - 1);
        }
        q = (Unk0207e554D *) ::operator new(0x88);
        if (q != 0) {
            Unk0207e554D *s = mUnk_7088[0];
            q->mUnk_00 = data_020e88e4;
            func_0208e5cc(OFFSET_PTR(CursorObjBase, q, 4), OFFSET_PTR(CursorObjBase, s, 4));
            q->mUnk_84 = 0;
            func_0208e238(q);
        }
        mUnk_7088[i] = q;
        func_0208e2fc(mUnk_7088[i], 0, 200);
    }
    func_020b45b8(&f, data_020eb248);
    mUnk_7074 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7074, 0);
    DC_FlushRange(mUnk_7074, func_020b4554(&f));
    func_020b5148(&u, mUnk_7074, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_7128[0] = new Obj(0);
    func_0202a088(mUnk_7128[0], t, 1, 1);
    func_02029f5c(mUnk_7128[0], 1);
    for (i = 1; i < 7; i++) {
        mUnk_7128[i] = new Obj(*mUnk_7128[0]);
    }
    func_020b45b8(&f, data_020eb25c);
    mUnk_7064 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7064, 0);
    DC_FlushRange(mUnk_7064, func_020b4554(&f));
    func_020b5148(&u, mUnk_7064, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    a = (CursorObjBase *) ::operator new(0xa4);
    if (a != 0) {
        func_0208e698(a, 0x800);
        a->mUnk_80 = 0;
    }
    mUnk_707c[0] = a;
    func_0208e040(mUnk_707c[0], t, 0, -2, 2, 1, 1);
    func_0208e160(mUnk_707c[0], 0);
    func_0208fdb4(mUnk_707c[0], 1, 0, 0, 0x26, 0x14);
    for (i = 1; i < 3; i++) {
        a = (CursorObjBase *) ::operator new(0xa4);
        if (a != 0) {
            func_0208e5cc(a, mUnk_707c[0]);
            a->mUnk_80 = 0;
        }
        mUnk_707c[i] = a;
        func_0208e160(mUnk_707c[i], i * 2);
        if (i == 2) {
            func_0208fdb4(mUnk_707c[i], 2, 8, 32, 0xa0, 0x8e);
        } else if (i == 1) {
            func_0208fdb4(mUnk_707c[i], 1, 0, 0, 0x26, 0x14);
            func_0208df64(mUnk_707c[i], 0, 2, -1);
        }
    }
    func_0207b554();
    if (func_0207dae0_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

#pragma thumb off

#pragma thumb on

void MenuFile::func_0207c73c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 11, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 16, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207c77c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 12, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 11, 4, 15, 28);
            func_0207ab7c(12);
            break;
        case 3:
            func_0207abcc(11, 11, 4, 15, 29);
            func_0207ab7c(12);
            break;
        case 4:
            func_0207abcc(11, 11, 4, 15, 30);
            func_0207ab7c(12);
            break;
        case 5:
            func_0207abcc(11, 11, 4, 15, 31);
            func_0207ab7c(12);
            break;
        case 6:
            func_0207abcc(11, 11, 4, 15, 32);
            func_0207ab7c(12);
            break;
        case 7:
            func_0207abcc(11, 11, 4, 15, 33);
            func_0207ab7c(12);
            break;
        case 8:
            func_0207abcc(11, 11, 4, 15, 34);
            func_0207ab7c(12);
            break;
        case 9:
            func_0207abcc(11, 11, 4, 15, 37);
            func_0207ab7c(12);
            break;
    }
}

void MenuFile::func_0207c8a4() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 12, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 11, 4, 13, 1);
            func_0207ab7c(12);
            break;
        case 3:
            func_0207abcc(11, 11, 4, 13, 2);
            func_0207ab7c(12);
            break;
        case 4:
            func_0207abcc(11, 11, 4, 13, 3);
            func_0207ab7c(12);
            break;
        case 5:
            func_0207abcc(11, 11, 4, 13, 4);
            func_0207ab7c(12);
            break;
        case 6:
            func_0207abcc(11, 11, 4, 13, 5);
            func_0207ab7c(12);
            break;
        case 7:
            func_0207abcc(11, 11, 4, 13, 6);
            func_0207ab7c(12);
            break;
        case 8:
            func_0207abcc(11, 11, 4, 13, 7);
            func_0207ab7c(12);
            break;
        case 9:
            func_0207abcc(11, 11, 4, 13, 8);
            func_0207ab7c(12);
            break;
        case 10:
            func_0207abcc(11, 11, 4, 13, 9);
            func_0207ab7c(12);
            break;
    }
}

void MenuFile::func_0207c9e8() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 11, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 13, 2, 0, 0);
            break;
        case 3:
            func_0207abcc(11, 14, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207ca44() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(14, 0, 1, 0, 0);
            break;
        case 1:
            func_0207abcc(11, 12, 2, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 15, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207ca94() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 8, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 1, 4, 9, 51);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 9, 52);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207cb08() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 8, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 1, 4, 8, 49);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 8, 50);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207cb7c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 1, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 1, 46);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 10, 48);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 9, 2, 0, 0);
            break;
        case 5:
            func_0207abcc(11, 10, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207cc14() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 2, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 7, 28);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 7, 29);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 1, 4, 7, 30);
            func_0207ab7c(10);
            break;
        case 5:
            func_0207abcc(11, 1, 4, 7, 31);
            func_0207ab7c(10);
            break;
        case 6:
            func_0207abcc(11, 1, 4, 7, 32);
            func_0207ab7c(10);
            break;
        case 7:
            func_0207abcc(11, 1, 4, 7, 33);
            func_0207ab7c(10);
            break;
        case 8:
            func_0207abcc(11, 1, 4, 7, 34);
            func_0207ab7c(10);
            break;
        case 9:
            func_0207abcc(11, 1, 4, 7, 37);
            func_0207ab7c(10);
            break;
        case 10:
            func_0207abcc(11, 1, 4, 7, 44);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207cd5c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 4, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 6, 15);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 6, 13);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 1, 4, 6, 16);
            func_0207ab7c(10);
            break;
        case 5:
            func_0207abcc(11, 1, 4, 6, 14);
            func_0207ab7c(10);
            break;
        case 6:
            func_0207abcc(11, 1, 4, 6, 26);
            func_0207ab7c(10);
            break;
        case 7:
            func_0207abcc(11, 1, 4, 6, 17);
            func_0207ab7c(10);
            break;
        case 8:
            func_0207abcc(11, 1, 4, 6, 23);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207ce64() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 4, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 6, 19);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 6, 21);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 1, 4, 6, 20);
            func_0207ab7c(10);
            break;
        case 5:
            func_0207abcc(11, 1, 4, 6, 22);
            func_0207ab7c(10);
            break;
        case 6:
            func_0207abcc(11, 1, 4, 6, 11);
            func_0207ab7c(10);
            break;
        case 7:
            func_0207abcc(11, 1, 4, 6, 12);
            func_0207ab7c(10);
            break;
        case 8:
            func_0207abcc(11, 1, 4, 6, 24);
            func_0207ab7c(10);
            break;
        case 9:
            func_0207abcc(11, 1, 4, 6, 27);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207cf8c() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 2, 3, 0, 0);
            break;
        case 1:
            break;
        case 2:
            func_0207abcc(11, 5, 2, 0, 0);
            break;
        case 3:
            func_0207abcc(11, 6, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207cfe8() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 2, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 1, 4, 2, 1);
            func_0207ab7c(10);
            break;
        case 3:
            func_0207abcc(11, 1, 4, 2, 2);
            func_0207ab7c(10);
            break;
        case 4:
            func_0207abcc(11, 1, 4, 2, 3);
            func_0207ab7c(10);
            break;
        case 5:
            func_0207abcc(11, 1, 4, 2, 4);
            func_0207ab7c(10);
            break;
        case 6:
            func_0207abcc(11, 1, 4, 2, 5);
            func_0207ab7c(10);
            break;
        case 7:
            func_0207abcc(11, 1, 4, 2, 6);
            func_0207ab7c(10);
            break;
        case 8:
            func_0207abcc(11, 1, 4, 2, 7);
            func_0207ab7c(10);
            break;
        case 9:
            func_0207abcc(11, 1, 4, 2, 8);
            func_0207ab7c(10);
            break;
        case 10:
            func_0207abcc(11, 1, 4, 2, 9);
            func_0207ab7c(10);
            break;
    }
}

void MenuFile::func_0207d128() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(11, 1, 3, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 3, 2, 0, 0);
            break;
        case 3:
            func_0207abcc(11, 4, 2, 0, 0);
            break;
        case 4:
            func_0207abcc(11, 7, 2, 0, 0);
            break;
    }
}

void MenuFile::func_0207d198() {
    switch (mUnk_8198) {
        case 0:
            func_0207abcc(14, 0, 1, 0, 0);
            break;
        case 1:
            func_0207abcc(11, 2, 2, 0, 0);
            break;
        case 2:
            func_0207abcc(11, 8, 2, 0, 0);
            break;
        case 3:
            func_0207abcc(4, mUnk_8188, 0, 1, 46);
            mUnk_81a5 = 0;
            func_0207ab7c(10);
            func_0207b038();
            break;
        case 4:
            if (mUnk_81a6 == 0) {
                func_0207abcc(4, mUnk_8188, 0, 0, 0);
                if (mUnk_81a5 == 0) {
                    mUnk_81a5 = 1;
                } else {
                    mUnk_81a5 = 0;
                }
                func_02079d88();
                func_020789b4();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
            }
            break;
    }
}

void MenuFile::func_0207d270() {
    s32 a;
    s32 n;
    if ((mUnk_8188 == 1 || mUnk_8188 == 11) && (mUnk_818c == 1 || mUnk_818c == 11)) {
        a = -1;
        if (func_02001af8(&data_020f1878->mUnk_1c) & 0x4000) {
            if (mUnk_7fc6 & 0x4000) {
                a = func_0207e15c();
            }
        } else {
            mUnk_81b0 = 0;
            if (mUnk_7fc6 & 0xf0) {
                a = func_0207e0a4();
            }
        }
        if (a != -1) {
            if (mUnk_819c >= 3 && a < 3) {
                if (mUnk_81a6 == 4) {
                    mUnk_81a8 = 2;
                    mUnk_81a6 = 1;
                } else if (mUnk_81a6 == 5) {
                    mUnk_81a8 = 2;
                    mUnk_81a6 = 3;
                    func_02079dd8();
                }
            }
            mUnk_819c = a;
        } else if (mUnk_7fc4 == 0) {
            if (mUnk_81a8 != 0 && mUnk_81a8 != 2) {
                mUnk_81a8 = 2;
            }
        }
        switch (a) {
            case 0:
            case 3:
                func_0208df44(mUnk_707c[0], 0, -2, 1, 0, 0);
                func_0207ac7c(-1);
                func_0207acdc();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(34);
                if (mUnk_81a8 != 0) {
                    mUnk_81a8--;
                }
                if (mUnk_81a8 != 0) {
                    func_02078c98(1);
                } else {
                    func_02078c98(4);
                }
                break;
            case 1:
            case 4:
                func_0208df44(mUnk_707c[1], 0, 2, 1, 0, 0);
                func_0207ac7c(1);
                func_0207acdc();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(33);
                if (mUnk_81a8 != 0) {
                    mUnk_81a8--;
                }
                if (mUnk_81a8 != 0) {
                    func_02078c98(1);
                } else {
                    func_02078c98(4);
                }
                break;
            case 2:
                n = (data_020f1878->mUnk_1c.mUnk_04 - 32) / 16;
                mUnk_81a8 = 2;
                if (mUnk_81a4 != n && mUnk_7fca[mUnk_81a0 + n] != 0) {
                    mUnk_81a4 = n;
                    func_0208df44(mUnk_707c[2], 0, 0, 1, 0, 0);
                    func_0208e140(mUnk_707c[2], 32, mUnk_81a4 * 16 + 32);
                    if (mUnk_81a8 != 0) {
                        func_02078c98(1);
                    } else {
                        func_02078c98(4);
                    }
                    OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
                }
                break;
            case 5:
                if (mUnk_7fc6 & 0x40) {
                    n = mUnk_81a4 - 1;
                    if (mUnk_81a8 != 0) {
                        mUnk_81a8--;
                    }
                    func_0208df44(mUnk_707c[0], 0, -2, 1, 0, 0);
                } else if (mUnk_7fc6 & 0x80) {
                    n = mUnk_81a4 + 1;
                    if (mUnk_81a8 != 0) {
                        mUnk_81a8--;
                    }
                    func_0208df44(mUnk_707c[1], 0, 2, 1, 0, 0);
                }
                if (mUnk_81a4 != n && mUnk_7fca[mUnk_81a0 + n] != 0) {
                    mUnk_81a4 = n;
                    func_0208df44(mUnk_707c[2], 0, 0, 1, 0, 0);
                    func_0208e140(mUnk_707c[2], 32, mUnk_81a4 * 16 + 32);
                    if (mUnk_81a8 != 0) {
                        func_02078c98(1);
                    } else {
                        func_02078c98(4);
                    }
                    OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
                }
                break;
            case 7:
                func_0208df44(mUnk_707c[0], 0, -2, 1, 0, 0);
                func_0207ac7c(-7);
                mUnk_81a4 = 0;
                func_0207acdc();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(34);
                if (mUnk_81a8 != 0) {
                    mUnk_81a8--;
                }
                if (mUnk_81a8 != 0) {
                    func_02078c98(1);
                } else {
                    func_02078c98(4);
                }
                break;
            case 6:
                func_0208df44(mUnk_707c[1], 0, 2, 1, 0, 0);
                func_0207ac7c(7);
                for (mUnk_81a4 = 6; mUnk_81a4 != 0; mUnk_81a4--) {
                    if (mUnk_7fca[mUnk_81a0 + mUnk_81a4] != 0) {
                        break;
                    }
                }
                func_0207acdc();
                OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(33);
                if (mUnk_81a8 != 0) {
                    mUnk_81a8--;
                }
                if (mUnk_81a8 != 0) {
                    func_02078c98(1);
                } else {
                    func_02078c98(4);
                }
                break;
        }
    }
}

void MenuFile::func_0207d670() {
    s32 a;
    if (mUnk_81a6 == 0) {
        mUnk_8198 = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
    }
    if (mUnk_8198 == -1) {
        if (mUnk_81a8 != 2) {
            a = func_0207e0a4();
            if (a != -1) {
                if (mUnk_819c == 5 && (u32) (a - 3) <= 1) {
                    mUnk_819c = a;
                }
            } else {
                a = func_0207e15c();
            }
            if (mUnk_819c != a || a == 2) {
                if (mUnk_81a6 == 5) {
                    mUnk_81a8 = 2;
                    mUnk_81a6 = 3;
                    func_02079dd8();
                }
            }
        }
        if (mUnk_81a8 == 0 || mUnk_81a6 == 0) {
            func_0207d270();
        }
        return;
    }
    switch (mUnk_8188) {
        case 1:
            func_0207d198();
            break;
        case 2:
            func_0207d128();
            break;
        case 3:
            func_0207cfe8();
            break;
        case 4:
            func_0207cf8c();
            break;
        case 5:
            func_0207ce64();
            break;
        case 6:
            func_0207cd5c();
            break;
        case 7:
            func_0207cc14();
            break;
        case 8:
            func_0207cb7c();
            break;
        case 9:
            func_0207cb08();
            break;
        case 10:
            func_0207ca94();
            break;
        case 11:
            func_0207ca44();
            break;
        case 12:
            func_0207c9e8();
            break;
        case 13:
            func_0207c8a4();
            break;
        case 14:
            func_0207c77c();
            break;
        case 15:
            func_0207c73c();
            break;
        case 16:
            func_0207c718();
            break;
    }
    if (mUnk_8198 > -1) {
        func_0207c450();
    }
}

void MenuFile::func_0207d7e8() {
    Unk020ea5c4 *p;
    s32 i;
    p = &data_020ea5c4[mUnk_818c];
    if (p != 0) {
        for (i = 0; i < p->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0 && i == p->mUnk_04 - 1) {
                if (mUnk_7088[0]->mUnk_80 == 0 && mUnk_7088[0]->mUnk_7f == 0) {
                    mUnk_8180 = 4;
                    mUnk_8188 = mUnk_818c;
                }
            }
        }
    }
}

void MenuFile::func_0207d860() {
    Unk020ea5c4 *p;
    s32 i;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    if (func_02020278(this) != 0 && func_0202025c(this) != 0) {
        p = &data_020ea5c4[mUnk_818c];
        if (p != 0) {
            d = 0;
            c = 0;
            b = 0;
            f = 0;
            e = 0;
            for (i = 0; i < 16; i++) {
                if (i < p->mUnk_04) {
                    if (i == 0) {
                        func_0208e350(mUnk_7088[i], 1);
                        func_0208e2fc(mUnk_7088[i], 0x102, p->mUnk_08[i].mUnk_02);
                        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), p->mUnk_08[i].mUnk_00,
                                      p->mUnk_08[i].mUnk_02, (u8) (p->mUnk_04 << 2), 18);
                    } else if (i == 4) {
                        func_0208e350(mUnk_7088[i], b);
                        func_0208e2fc(mUnk_7088[i], 0x102, p->mUnk_08[i].mUnk_02);
                        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), p->mUnk_08[i].mUnk_00,
                                      p->mUnk_08[i].mUnk_02, (u8) ((i - 1) << 2), 18);
                    } else {
                        if (mUnk_818c == 2) {
                            func_0208e350(mUnk_7088[i], 7);
                            func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, c, c, 74, 28);
                        } else {
                            func_0208e350(mUnk_7088[i], 4);
                            func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, d, d, 64, 28);
                        }
                        func_0208e2fc(mUnk_7088[i], 0x102, p->mUnk_08[i].mUnk_02);
                        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), p->mUnk_08[i].mUnk_00,
                                      p->mUnk_08[i].mUnk_02, (u8) ((i - 1) << 2), 18);
                    }
                    func_0208e334(mUnk_7088[i], e);
                } else {
                    func_0208e458(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4));
                    func_0208e2fc(mUnk_7088[i], f, 200);
                    func_0208e334(mUnk_7088[i], 1);
                }
            }
        }
        func_0207ba68(mUnk_818c);
        func_0207b724(mUnk_818c);
        mUnk_8180 = 3;
    }
}

void MenuFile::func_0207da4c() {
    switch (mUnk_8180) {
        case 0:
            break;
        case 1:
            func_0207d860();
            break;
        case 2:
            break;
        case 3:
            func_0207d7e8();
            break;
        case 4:
            func_0207d670();
            break;
        case 5:
            func_0207c418();
            break;
        case 6:
            func_0207c338();
            break;
        case 7:
            func_0207c108();
            break;
        case 8:
            func_0207c088();
            break;
        case 9:
            func_0207bfe8();
            break;
        case 10:
            func_0207bf94();
            break;
        case 11:
            func_0207be3c();
            break;
        case 12:
            func_0207bd4c();
            break;
        case 13:
            func_0207bc10();
            break;
        case 14:
            func_0207bb48();
            break;
        case 15:
            func_0207babc();
            break;
    }
}
#pragma thumb off

#pragma thumb on

void MenuFile::func_0207b554() {
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    u16 h;
    if ((mUnk_8188 == 1 || mUnk_8188 == 11) && (mUnk_818c == 1 || mUnk_818c == 11)) {
        if (mUnk_81a0 != 0) {
            func_0208e140(mUnk_707c[0], 64, 9);
            func_0208e020(mUnk_707c[0], 0);
            mUnk_707c[0]->mUnk_69 = 1;
        } else {
            func_0208e020(mUnk_707c[0], 1);
            mUnk_707c[0]->mUnk_69 = 0;
        }
        if (mUnk_81a2 > mUnk_81a0 + 7) {
            func_0208e140(mUnk_707c[1], 64, 143);
            func_0208e020(mUnk_707c[1], 0);
            mUnk_707c[1]->mUnk_69 = 1;
        } else {
            func_0208e020(mUnk_707c[1], 1);
            mUnk_707c[1]->mUnk_69 = 0;
        }
        n = mUnk_81a4;
        if (mUnk_7fca[mUnk_81a0 + n] != 0) {
            func_0208e140(mUnk_707c[2], 32, n * 16 + 32);
            func_0208e020(mUnk_707c[2], 0);
            mUnk_707c[2]->mUnk_69 = 1;
        } else {
            func_0208e020(mUnk_707c[2], 1);
        }
    } else {
        for (i = 0, k = 0; i < 3; i++) {
            func_0208e020(mUnk_707c[i], 1);
            mUnk_707c[i]->mUnk_69 = k;
        }
    }
    for (i = 0, j = 0; i < 7; i++) {
        func_02029f10(mUnk_7128[i], 16 - mUnk_8190, i * 16 + 32);
        if (16 - mUnk_8190 >= 0) {
            h = mUnk_7fca[mUnk_81a0 + i];
            if (mUnk_8178 < 11) {
                if (h != 0 && func_02079fbc(h) != 0) {
                    func_02029f5c(mUnk_7128[i], j);
                } else {
                    func_02029f5c(mUnk_7128[i], 1);
                }
            } else {
                if (h != 0 && func_02079f04(h) != 0) {
                    func_02029f5c(mUnk_7128[i], j);
                } else {
                    func_02029f5c(mUnk_7128[i], 1);
                }
            }
        } else {
            func_02029f5c(mUnk_7128[i], 1);
        }
    }
}

void MenuFile::func_0207b724(s32 a) {
    s32 i;
    s32 k;
    switch (a) {
        case 7:
            for (i = 1; i < 10; i++) {
                func_0202a148(mUnk_7100[i], data_020e8600[i]);
                func_0208e448((CursorObjBase *) ((u8 *) mUnk_7088[i + 1] + 4), mUnk_7100[i], 24, 8);
            }
            break;
        case 14:
            for (i = 1; i < 10; i++) {
                func_0202a148(mUnk_7100[i], data_020e8600[i]);
                func_0208e448((CursorObjBase *) ((u8 *) mUnk_7088[i + 1] + 4), mUnk_7100[i], 24, 8);
            }
            break;
        default:
            for (i = 1, k = 0; i < 10; i++) {
                func_02029f10(mUnk_7100[i], k, 200);
            }
            break;
    }
}

static inline Unk020f4fd0 *func_0207b7c0_inline2() {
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
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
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
            if ((f.mStat & 0x10) != 0 ? 1 : 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::func_0207b7c0(s32 a, s32 b) {
    s32 i;
    Unk020ea5c4 *e;
    Unk020f4fd0 *g;
    u16 *w;
    u32 *q;
    u32 m;
    u16 h;
    if (b < 14) {
        i = b;
        if (func_0202a140((Obj *) ((u8 *) mUnk_7088[b] + 4)) == 6 ||
            func_0202a140((Obj *) ((u8 *) mUnk_7088[b] + 4)) == 7) {
            if (b == 1) {
                i = b + 10;
            } else {
                i = b + 9;
            }
        }
        e = &data_020ea5c4[a];
        if (i < 11) {
            func_02096610(&mUnk_3f90, 8, 2, (u32 *) ((u8 *) this + 0x3d10));
        } else {
            func_02096610(&mUnk_3f90, 10, 2, (u32 *) ((u8 *) this + 0x3d10));
        }
        g = func_0207b7c0_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        switch (func_0202a140((Obj *) ((u8 *) mUnk_7088[b] + 4))) {
            case 0:
                func_02096608(&mUnk_3f90, 1, 9, 0);
                break;
            case 1:
                func_02096608(&mUnk_3f90, 3, 5, 0);
                break;
            case 2:
                func_02096608(&mUnk_3f90, 2, 6, 0);
                break;
            case 3:
            case 6:
                func_02096608(&mUnk_3f90, 1, 7, 0);
                break;
            case 4:
            case 7:
                func_02096608(&mUnk_3f90, 1, 8, 0);
                break;
        }
        mUnk_3f90.mUnk_00 &= ~2;
        func_020965f8(&mUnk_3f90, 0, 0);
        func_020965e8(&mUnk_3f90, 0, 0);
        func_02096524(&mUnk_3f90);
        w = func_02097f74(data_020f474c, 22, e->mUnk_0c[b]);
        func_02096594(&mUnk_3f90, w);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        q = mUnk_3f90.mUnk_04;
        m = mUnk_70c8[0]->mUnk_20->mUnk_00->mUnk_00;
        h = mUnk_3f90.mUnk_08;
        if (i < 11) {
            GX_LoadOBJ(q, m + (b << 9), h);
        } else {
            GX_LoadOBJ(q, m + (((i - 11) * 20 + 176) << 5), h);
        }
        func_02029f10(mUnk_70c8[b], 0, 200);
        func_0202a148(mUnk_70c8[b], i);
        func_0208e448((CursorObjBase *) ((u8 *) mUnk_7088[b] + 4), mUnk_70c8[b], 0, 4);
        if (e->mUnk_0c[b] != 0xd40001) {
            func_02029f5c(mUnk_70c8[b], 0);
        } else {
            func_02029f5c(mUnk_70c8[b], 1);
        }
    }
}

void MenuFile::func_0207ba68(s32 a) {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[a];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            func_0207b7c0(a, i);
        }
        for (; i < 14; i++) {
            func_02029f10(mUnk_70c8[i], 0, 200);
            func_02029f5c(mUnk_70c8[i], 1);
        }
    }
}

void MenuFile::func_0207babc() {
    Unk020ea5c4 *e;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        if (mUnk_7088[1]->mUnk_80 == 0 && mUnk_7088[1]->mUnk_7f == 0 && mUnk_7088[0]->mUnk_80 == 0 &&
            mUnk_7088[0]->mUnk_7f == 0) {
            mUnk_8180 = 0;
            mUnk_8188 = mUnk_818c;
            mUnk_81ad = 1;
            func_0208cca4(this, 1, 1, 10, 0);
            func_02065ccc(data_020f458c, 16);
        }
    }
}

void MenuFile::func_0207bb48() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (i < 0) {
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), -82,
                              func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4)), (u8) (i << 2), 18);
            } else if (i == 0) {
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), 0x102,
                              func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4)), 0, 18);
            } else {
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), 0x102,
                              func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4)), (u8) ((5 - i) << 2), 18);
            }
        }
    }
    mUnk_8180 = 15;
}

void MenuFile::func_0207bc10() {
    s32 n;
    s16 l;
    s32 i;
    s32 t;
    s16 x;
    s16 y;
    n = data_020ea5c8[mUnk_8188 << 4];
    if (mUnk_8188 == 1 || mUnk_8188 == 11) {
        l = data_020ea5cc[mUnk_818c].mUnk_00[1].mUnk_00;
        for (i = 0; i < n; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0) {
                t = func_02029ef4((u8 *) mUnk_7088[i] + 4);
                x = t;
                y = func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4));
                if ((s16) t > l) {
                    x -= 18;
                    if (x < l) {
                        x = l;
                    }
                    func_0208e2fc(mUnk_7088[i], x, y);
                } else if (l == func_02029ef4((u8 *) mUnk_7088[0] + 4)) {
                    mUnk_8180 = 7;
                }
            }
        }
    } else {
        for (i = 0; i < n; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0) {
                t = func_02029ef4((u8 *) mUnk_7088[i] + 4);
                x = t;
                y = func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4));
                if ((s16) t < 176) {
                    x += 18;
                    if (x > 176) {
                        x = 176;
                    }
                    func_0208e2fc(mUnk_7088[i], x, y);
                } else if (func_02029ef4((u8 *) mUnk_7088[0] + 4) == 176) {
                    mUnk_8180 = 7;
                }
            }
        }
    }
}

void MenuFile::func_0207bd4c() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0 && i == e->mUnk_04 - 1 &&
                mUnk_7088[1]->mUnk_80 == 0 && mUnk_7088[1]->mUnk_7f == 0 && mUnk_7088[2]->mUnk_80 == 0 &&
                mUnk_7088[2]->mUnk_7f == 0) {
                if (mUnk_8188 == 1 || mUnk_8188 == 11) {
                    if (mUnk_818c == 1 || mUnk_818c == 11) {
                        mUnk_8180 = 7;
                    } else {
                        mUnk_8180 = 13;
                        mUnk_81a7 = 1;
                    }
                } else if (mUnk_818c == 1 || mUnk_818c == 11) {
                    if (mUnk_8198 == 1) {
                        mUnk_8180 = 13;
                    } else {
                        mUnk_8180 = 6;
                    }
                } else if (mUnk_8198 == 1) {
                    mUnk_8180 = 7;
                } else {
                    mUnk_8180 = 6;
                }
            }
        }
    }
}

void MenuFile::func_0207be3c() {
    Unk020ea5c4 *e;
    s32 i;
    u8 d;
    s32 y;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (i < 1) {
                y = func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4));
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), (u16) func_02029ef4((u8 *) mUnk_7088[i] + 4),
                              (u16) y, 0, 18);
            } else {
                d = 0;
                if (mUnk_8198 > 0 && i == 2 && mUnk_8188 != 1 && mUnk_8188 != 11) {
                    d = 20;
                }
                if (mUnk_8198 == 0) {
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else if (mUnk_8198 == 1 && (mUnk_8188 == 1 || mUnk_8188 == 11)) {
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else if (i == 1) {
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else {
                    s32 r = func_02029eec((Obj *) ((u8 *) mUnk_7088[2] + 4));
                    s32 t = func_02029ef4((u8 *) mUnk_7088[2] + 4);
                    func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), t, r, d, 18);
                }
            }
        }
    }
    mUnk_8180 = 12;
}

void MenuFile::func_0207bf94() {
    if (mUnk_7088[4]->mUnk_80 == 0 && mUnk_7088[4]->mUnk_7f == 0) {
        mUnk_8188 = mUnk_818c;
        mUnk_8180 = 4;
        func_0207ba68(mUnk_8188);
        func_0207b038();
        func_0207b724(mUnk_8188);
    }
}

void MenuFile::func_0207bfe8() {
    if (mUnk_818c == 1) {
        func_0208e2fc(mUnk_7088[4], 0x102, 106);
        func_0208e350(mUnk_7088[4], 4);
        func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[4] + 4), 1, 0, 0, 64, 28);
        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[4], 4), 176, 106, 0, 18);
        func_0208e334(mUnk_7088[4], 0);
        func_0207ba68(mUnk_818c);
        func_0207b724(mUnk_818c);
    } else {
        func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[4], 4), 0x102, 106, 0, 18);
    }
    mUnk_8180 = 10;
}

void MenuFile::func_0207c088() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_818c];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (mUnk_7088[i]->mUnk_80 == 0 && mUnk_7088[i]->mUnk_7f == 0 && i == e->mUnk_04 - 1 &&
                mUnk_7088[0]->mUnk_80 == 0 && mUnk_7088[0]->mUnk_7f == 0) {
                mUnk_8180 = 4;
                mUnk_8188 = mUnk_818c;
                func_0207b038();
            }
        }
    }
}

// non-matching: frame, pool, regs, order: sub sp, #52 vs sub sp, #68; the pointer to data_020ea5c4 plus the scaled
// index in r7 vs at [sp, #8]; the loop counter at [sp, #8] vs [sp, #12]; the object pointer in r5 vs r6; the nine
// stores of zero to sp slots at +0x1e to +0x2c vs +0x18 to +0x3c; 119 words differ (first +0x0)
void MenuFile::func_0207c108() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_818c];
    if (e != 0) {
        for (i = 0; i < 16; i++) {
            func_0208e2c4(mUnk_7088[i], 1);
            if (i >= e->mUnk_04) {
                func_0208e458(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4));
                func_0208e2fc(mUnk_7088[i], 0, 200);
                func_0208e334(mUnk_7088[i], 1);
            } else if (i == 0) {
                func_0208e350(mUnk_7088[i], 1);
                func_0208e2fc(mUnk_7088[i], e->mUnk_08[i].mUnk_00, e->mUnk_08[i].mUnk_02);
            } else {
                if (i == 1 && mUnk_818c != 1 && mUnk_818c != 11) {
                    if (mUnk_8188 == 2 || mUnk_818c == 4) {
                        func_0208e350(mUnk_7088[i], 6);
                        func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 74, 28);
                    } else {
                        func_0208e350(mUnk_7088[i], 3);
                        func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                    }
                    mUnk_7088[i]->mUnk_84->mUnk_50 = 0;
                    mUnk_7088[i]->mUnk_84->mUnk_52 = 0;
                } else if (i == 4 && (mUnk_818c == 1 || mUnk_818c == 11)) {
                    func_0208e350(mUnk_7088[i], 0);
                    func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                    mUnk_7088[i]->mUnk_84->mUnk_50 = 2;
                    mUnk_7088[i]->mUnk_84->mUnk_52 = 2;
                } else {
                    if (mUnk_818c == 2) {
                        func_0208e350(mUnk_7088[i], 7);
                        func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 74, 28);
                    } else {
                        func_0208e350(mUnk_7088[i], 4);
                        func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                    }
                    mUnk_7088[i]->mUnk_84->mUnk_50 = 2;
                    mUnk_7088[i]->mUnk_84->mUnk_52 = 2;
                }
                func_0208e2fc(mUnk_7088[i], e->mUnk_08[1].mUnk_00, e->mUnk_08[1].mUnk_02);
                func_0208e468(OFFSET_PTR(CursorObjBase, mUnk_7088[i], 4), e->mUnk_08[i].mUnk_00, e->mUnk_08[i].mUnk_02,
                              0, 18);
                func_0208e334(mUnk_7088[i], 0);
            }
            if (i < 14) {
                func_0202a148(mUnk_70c8[0], i);
            }
        }
    }
    func_0207ba68(mUnk_818c);
    func_0207b724(mUnk_818c);
    mUnk_8180 = 8;
}

void MenuFile::func_0207c338() {
    Unk020ea5c4 *e;
    s32 i;
    s16 a;
    s16 b;
    s16 x;
    s16 y;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        a = func_02029ef4((u8 *) mUnk_7088[1] + 4);
        b = func_02029eec((Obj *) ((u8 *) mUnk_7088[1] + 4));
        for (i = 2; i < e->mUnk_04; i++) {
            x = func_02029ef4((u8 *) mUnk_7088[i] + 4);
            y = func_02029eec((Obj *) ((u8 *) mUnk_7088[i] + 4));
            if (b < y) {
                y -= 18;
                if (b > y) {
                    y = b;
                }
            } else if (a < x) {
                x -= 18;
                if (a > x) {
                    x = a;
                }
            } else if (mUnk_818c == 1 || mUnk_818c == 11) {
                mUnk_8180 = 13;
                mUnk_81a7 = 2;
            } else {
                mUnk_8180 = 7;
            }
            func_0208e2fc(mUnk_7088[i], x, y);
        }
    }
}

void MenuFile::func_0207c418() {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (mUnk_7088[i]->mUnk_68 != 0) {
            break;
        }
    }
    if (i == 16) {
        mUnk_8180 = mUnk_8184;
    }
}

void MenuFile::func_0207c450() {
    s32 n;
    s32 x;
    s32 y;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    n = mUnk_8198;
    if (n != 0) {
        if (mUnk_8188 == 1 || mUnk_8188 == 11) {
            if ((u32) (n - 3) <= 1) {
                mUnk_8198 = ~0;
            } else if (n == 1) {
                func_0208e350(mUnk_7088[n], 3);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 64, 28);
            } else {
                x = func_02029ef4((u8 *) mUnk_7088[n] + 4);
                y = func_02029eec((Obj *) ((u8 *) mUnk_7088[mUnk_8198] + 4));
                a = func_02029ef4((u8 *) mUnk_7088[1] + 4);
                b = func_02029eec((Obj *) ((u8 *) mUnk_7088[1] + 4));
                c = func_0202a140(mUnk_7088[mUnk_8198]->mUnk_70);
                d = func_0202a140(mUnk_7088[1]->mUnk_70);
                func_0208e2fc(mUnk_7088[mUnk_8198], (s16) a, (s16) b);
                func_0202a148(mUnk_7088[mUnk_8198]->mUnk_70, d);
                func_0208e2fc(mUnk_7088[1], (s16) x, (s16) y);
                func_0208e350(mUnk_7088[1], 3);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[1] + 4), 1, 0, 0, 64, 28);
                func_0202a148(mUnk_7088[1]->mUnk_70, c);
                n = 1;
            }
        } else if (n == 1) {
            return;
        } else if (n == 2) {
            if (mUnk_8188 == 2) {
                func_0208e350(mUnk_7088[n], 6);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 74, 28);
            } else {
                func_0208e350(mUnk_7088[n], 3);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 64, 28);
            }
        } else {
            x = func_02029ef4((u8 *) mUnk_7088[n] + 4);
            y = func_02029eec((Obj *) ((u8 *) mUnk_7088[mUnk_8198] + 4));
            a = func_02029ef4((u8 *) mUnk_7088[2] + 4);
            b = func_02029eec((Obj *) ((u8 *) mUnk_7088[2] + 4));
            c = func_0202a140(mUnk_7088[mUnk_8198]->mUnk_70);
            d = func_0202a140(mUnk_7088[2]->mUnk_70);
            func_0208e2fc(mUnk_7088[mUnk_8198], (s16) a, (s16) b);
            func_0202a148(mUnk_7088[mUnk_8198]->mUnk_70, d);
            func_0208e2fc(mUnk_7088[2], (s16) x, (s16) y);
            if (mUnk_8188 == 2) {
                func_0208e350(mUnk_7088[2], 6);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[2] + 4), 1, 0, 0, 74, 28);
            } else {
                func_0208e350(mUnk_7088[2], 3);
                func_0208fdb4((CursorObjBase *) ((u8 *) mUnk_7088[2] + 4), 1, 0, 0, 64, 28);
            }
            func_0202a148(mUnk_7088[2]->mUnk_70, c);
            n = 2;
        }
    }
    func_0208e1d4(mUnk_7088[n], 2, 2, 10, 5);
    func_0208e2c4(mUnk_7088[n], 0);
}

void MenuFile::func_0207c718() {
    if (mUnk_8198 == 0) {
        func_0207abcc(11, 15, 3, 0, 0);
    }
}
#pragma thumb off

#pragma thumb on

static inline s32 func_0207b038_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_0207b038_inline2() {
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
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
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
            if (func_0207b038_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::func_0207b038() {
    u16 *r;
    u16 *p;
    u16 h;
    u32 q;
    Unk020f4fd0 *g;
    func_02029f10(mUnk_7100[0], 0, 200);
    func_02096610(&mUnk_3f90, 12, 2, &mUnk_11d0);
    g = func_0207b038_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 1, 2, 3);
    mUnk_3f90.mUnk_00 &= ~2;
    r = (u16 *) func_020b20e8(200);
    switch (mUnk_8178) {
        case 1:
            switch (mUnk_817c) {
                case 46:
                    func_02090248(0, r, 0xd4005f, 1);
                    break;
                case 47:
                    func_02090248(func_02090248(0, r, 0xd40061, 0), r, 0xd4005f, 1);
                    break;
            }
            break;
        case 12:
            switch (mUnk_817c) {
                case 46:
                    func_02090248(func_02090248(0, r, 0xd40060, 0), r, 0xd4005f, 1);
                    break;
                case 47:
                    func_02090248(func_02090248(0, r, 0xd40061, 0), r, 0xd4005f, 1);
                    break;
            }
            break;
        case 2:
        case 13:
            func_02090248(func_02090248(func_02090248(0, r, 0xd40033, 0), r, 0xd40071, 0), r,
                          data_020e9338[mUnk_817c - 1], 1);
            break;
        case 3:
            func_02090248(func_02090248(func_02090248(0, r, 0xd40034, 0), r, 0xd40071, 0), r,
                          data_020e94d0[mUnk_817c - 10], 1);
            break;
        case 6:
            func_02090248(0, r, data_020e9560[mUnk_817c - 10], 1);
            break;
        case 7:
        case 15:
            func_02090248(func_02090248(0, r, 0xd40038, 0), r, 0xd40071, 1);
            func_02029f10(mUnk_7100[0], 220, 4);
            func_0202a148(mUnk_7100[0], mUnk_817c - 28);
            break;
        case 8:
        case 16:
            switch (mUnk_817c) {
                case 49:
                    func_02090248(0, r, 0xd40063, 1);
                    break;
                case 50:
                    func_02090248(0, r, 0xd40064, 1);
                    break;
            }
            break;
        case 9:
        case 17:
            switch (mUnk_817c) {
                case 51:
                    func_02090248(0, r, 0xd40066, 1);
                    break;
                case 52:
                    func_02090248(0, r, 0xd40067, 1);
                    break;
            }
            break;
        case 10:
            func_02090248(0, r, 0xd40037, 1);
            break;
    }
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    h = mUnk_3f90.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fc4)) + 0x260;
    func_020b6674(data_020f5008, 63, (s32) mUnk_3f90.mUnk_04, q, h);
    if ((u32) mUnk_8188 <= 1) {
        p = func_02097f74(data_020f474c, 22, 0xd4007b);
    } else if (mUnk_8188 == 11) {
        p = func_02097f74(data_020f474c, 22, 0xd4007c);
    } else {
        p = func_02097f74(data_020f474c, 22, 0xd4007d);
    }
    func_02096610(&mUnk_3f90, 28, 2, (u32 *) ((u8 *) &mUnk_11d0 + 0x300));
    g = func_0207b038_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 1, 2, 3);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, p);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    h = mUnk_3f90.mUnk_08;
    q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fc4)) + 0x560;
    func_020b6674(data_020f5008, 63, (s32) mUnk_3f90.mUnk_04, q, h);

    func_020b20b0(r);
}

#pragma thumb off

#pragma thumb on

static inline void func_0207acdc_inline(Unk02096248 *a, u8 *p, u32 o) {
    o = o << 5;
    o &= ~3;
    func_02096610(a, 19, 2, (u32 *) (p + o));
}

static inline Unk02096248B *func_0207acdc_inline3(UnkStruct_020e89dc *e) {
    FSFile f;
    u32 n;
    const char *u;
    s32 s;
    Unk02096248B *r = (Unk02096248B *) ::operator new(12);
    if (r != 0) {
        u8 a = e->mUnk_0d;
        s = e->mUnk_08;
        u = e->mUnk_04;
        r->mUnk_08 = e->mUnk_0c;
        r->mUnk_09 = a;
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
        if ((f.mStat & 0x10) != 0 ? 1 : 0) {
            FS_CloseFile(&f);
        }
    }
    return r;
}

static inline Unk020f4fd0 *func_0207acdc_inline2() {
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        g->mUnk_00 = func_0207acdc_inline3(e);
    }
    return g;
}

static inline s32 func_0207acdc_inline4(u16 *w, s32 v) {
    s32 t = func_02090248(0, w, 0xd4007e, 0);
    t = func_020901d4(t, w, v, 3, 1, 0);
    t = func_02090248(t, w, 0xd40071, 0);
    return t;
}

void MenuFile::func_0207acdc() {
    Unk020f4fd0 *g;
    u16 *p;
    u16 *o;
    s32 a;
    s32 b;
    s32 i;
    s32 t;
    u16 v1;
    u16 v;
    u16 *w;
    u32 q;
    w = (u16 *) func_020b20e8(200);
    a = 63;
    b = 0;
    for (i = 0; i < 7; i++) {
        func_0207acdc_inline(&mUnk_3f90, (u8 *) this + 0x1bd0, b);
        g = func_0207acdc_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        if (((mUnk_81a0 + i) & 1) != 0) {
            func_02096608(&mUnk_3f90, 1, 2, 3);
        } else {
            func_02096608(&mUnk_3f90, 1, 2, 4);
        }
        mUnk_3f90.mUnk_00 &= ~2;
        v1 = mUnk_7fca[mUnk_81a0 + i];
        if (v1 != 0) {
            if (mUnk_8178 < 11) {
                Unk0207e554C c = mUnk_7150.mUnk_04[v1];
                if (v1 != 0) {
                    t = func_0207acdc_inline4(w, v1);
                    if (func_0207a018(v1) != 0 || func_02079fbc(v1) != 0) {
                        if (c.mUnk_02 == 213) {
                            p = func_02098000(data_020f474c, c.mUnk_02, mUnk_81ac);
                        } else {
                            p = func_02098000(data_020f474c, c.mUnk_02, 0);
                        }
                        func_0209026c(t, w, p, 1);
                    } else {
                        func_02090248(t, w, 0xd40070, 1);
                    }
                } else {
                    func_0209026c(0, w, data_020e8548, 1);
                }
            } else {
                Unk0207e554B d = mUnk_7150.mUnk_08[v1];
                if (v1 != 0) {
                    t = func_02090248(func_020901d4(0, w, v1, 2, 1, 0), w, 0xd40071, 0);
                    p = func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[d.mUnk_00].mUnk_04);
                    func_0209026c(t, w, p, 1);
                } else {
                    func_0209026c(0, w, data_020e8548, 1);
                }
            }
            o = w;
        } else {
            o = data_020e8548;
        }
        func_020965f8(&mUnk_3f90, 16, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, o);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        v = mUnk_3f90.mUnk_08;
        q = func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_6fec)) + (a << 5);
        func_020b6674(data_020f5008, 64, (s32) mUnk_3f90.mUnk_04, q, v);
        a += 38;
        b += 38;
    }
    func_020b20b0(w);
}
#pragma thumb off

#pragma thumb on

static inline s32 func_02079dd8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0207a9a0_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void MenuFile::func_02079d88() {
    if (mUnk_7150.mUnk_14 != 0) {
        func_0207932c(mUnk_7fca[mUnk_81a0 + mUnk_81a4]);
    } else {
        func_02078df0(mUnk_7fca[mUnk_81a0 + mUnk_81a4]);
    }
}

void MenuFile::func_02079dd8() {
    Unk020b4f84 u;
    FSFile f;
    u32 n;
    u32 m;
    u8 *p;
    Unk0202ba08C *c;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_6fbc == 0) {
        func_020b45b8(&f, data_020eb158);
        n = func_020b4554(&f);
        func_020b45b8(&f, data_020eb170);
        m = func_020b4554(&f);
        if (n < m) {
            n = func_020b4554(&f);
        }
        mUnk_6fbc = func_020b20e8(((n >> 2) + 1) << 2);
        func_0202b6f4((Unk0202ba08 *) &mUnk_7014, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_7014, mUnk_5fb4);
        func_0202b5c8((Unk0202ba08 *) &mUnk_7014, 5, 0x2800, 0x60, 0x800);
    }
    if (mUnk_7150.mUnk_14 != 0) {
        func_020b45b8(&f, data_020eb158);
    } else {
        func_020b45b8(&f, data_020eb170);
    }
    func_020b44a0(&f, mUnk_6fbc, 0);
    DC_FlushRange(mUnk_6fbc, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fbc, func_020b4554(&f));
    p = func_020b4f84(&u, 0);
    c = ((Unk0202ba08B *) p)->mUnk_04;
    if (mUnk_7150.mUnk_14 == 0) {
        c->mUnk_04 = 0x1060;
    }
    func_0202b708((Unk0202ba08 *) &mUnk_7014, (Unk0202ba08B *) p, 5, 0, 0);
    if (func_02079dd8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

s32 MenuFile::func_02079f04(s32 a) {
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    if (func_02019208(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_00) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::func_02079f60(s32 a) {
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    if (func_0201920c(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_00) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::func_02079fbc(s32 a) {
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    if (func_02019218(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_02) == 1) {
        return 1;
    }
    return 0;
}

s32 MenuFile::func_0207a018(s32 a) {
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    if (func_02019250(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], v.mUnk_02) == 1) {
        return 1;
    }
    return 0;
}

void MenuFile::func_0207a074() {
    switch (mUnk_81a7) {
        case 1:
        case 4:
            mUnk_8190 += 16;
            if (mUnk_8190 > 160) {
                mUnk_8190 = 160;
                mUnk_81a7 = 0;
            }
            break;
        case 2:
            mUnk_8190 -= 16;
            if (mUnk_8190 < 0) {
                mUnk_8190 = 0;
                mUnk_81a7 = 0;
            }
            break;
    }
    func_020b66c8(data_020f5008, 97, mUnk_8190 & 0x1ff, 0);
}

void MenuFile::func_0207a0e8(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::func_0207a148(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::func_0207a1a8() {
    s32 t;
    u16 k;
    s32 j;
    s32 x;
    s32 y;
    switch (mUnk_817c) {
        case 28:
            t = 2;
            break;
        case 29:
            t = 3;
            break;
        case 30:
            t = 4;
            break;
        case 31:
            t = 5;
            break;
        case 32:
            t = 6;
            break;
        case 33:
            t = 7;
            break;
        case 34:
            t = 10;
            break;
        case 35:
            t = 9;
            break;
        case 36:
            t = 13;
            break;
        case 37:
            t = 14;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            Unk0207e554B v = mUnk_7150.mUnk_08[k];
            for (x = 0; x < 4; x++) {
                for (y = 0; y < 4; y++) {
                    if (t == ((Unk020f4734B *) ((u8 *) data_020f4734->mUnk_04 + v.mUnk_00 * 80))
                                 ->mUnk_20[x]
                                 .mUnk_04[y]
                                 .mUnk_00) {
                        if (func_02079f60(k) != 0 || func_02079f04(k) != 0) {
                            mUnk_7fca[j] = k;
                            mUnk_81a2 = mUnk_81a2 + 1;
                        }
                        x = 4;
                        y = x;
                    }
                }
            }
            if (mUnk_7fca[j] != 0) {
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void MenuFile::func_0207a2e4(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 47; j++) {
        while (k <= 47) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079f60(v) != 0 || func_02079f04(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 48;
            }
        }
        if (k > 47) {
            break;
        }
    }
}

void MenuFile::func_0207a350() {
    u16 k = 0;
    s32 j = 0;
    s16 *q = &mUnk_81a2;
    for (; j < 46; j++) {
        while (k < 46) {
            k = k + 1;
            if (func_02079f60(k) != 0 || func_02079f04(k) != 0) {
                mUnk_7fca[j] = k;
                *q = *q + 1;
                break;
            }
        }
        if (k > 46) {
            break;
        }
    }
}

void MenuFile::func_0207a3ac(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::func_0207a418() {
    s32 t;
    u16 k;
    s32 j;
    switch (mUnk_817c) {
        case 28:
            t = 2;
            break;
        case 29:
            t = 3;
            break;
        case 30:
            t = 4;
            break;
        case 31:
            t = 5;
            break;
        case 32:
            t = 6;
            break;
        case 33:
            t = 7;
            break;
        case 34:
            t = 10;
            break;
        case 35:
            t = 9;
            break;
        case 36:
            t = 13;
            break;
        case 37:
            t = 14;
            break;
        case 38:
            t = 28;
            break;
        case 40:
            t = 17;
            break;
        case 42:
            t = 18;
            break;
        case 43:
            t = 24;
            break;
        case 44:
            t = 23;
            break;
        case 45:
            t = 30;
            break;
        default:
            return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            Unk0207e554C v = mUnk_7150.mUnk_04[k];
            if (v.mUnk_00 != 0 && t == data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_2c->mUnk_08 &&
                func_02079fbc(k) != 0) {
                mUnk_7fca[j] = k;
                mUnk_81a2 = mUnk_81a2 + 1;
                break;
            }
        }
        if (k >= 214) {
            break;
        }
    }
}

void MenuFile::func_0207a524() {
    u16 k;
    s32 j;
    u16 t = mUnk_817c - 10;
    if (mUnk_817c < 10 || mUnk_817c > 27) {
        return;
    }
    k = 0;
    if (mUnk_817c == 27) {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                Unk0207e554C v = mUnk_7150.mUnk_04[k];
                if ((v.mUnk_00 == 191 || v.mUnk_00 == 193) && func_02079fbc(k) != 0) {
                    mUnk_7fca[j] = k;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            }
            if (k >= 214) {
                break;
            }
        }
    } else {
        for (j = 0; j < 214; j++) {
            while (k < 213) {
                k = k + 1;
                Unk0207e554C v = mUnk_7150.mUnk_04[k];
                if (v.mUnk_00 != 0 && t == data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_30->mUnk_0c &&
                    func_02079fbc(k) != 0) {
                    mUnk_7fca[j] = k;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            }
            if (k >= 214) {
                break;
            }
        }
    }
}

void MenuFile::func_0207a630() {
    u16 k;
    s32 j;
    u16 t = mUnk_817c - 10;
    if (mUnk_817c < 10 || t > 16) {
        return;
    }
    k = 0;
    for (j = 0; j < 214; j++) {
        while (k < 213) {
            k = k + 1;
            Unk0207e554C v = mUnk_7150.mUnk_04[k];
            if ((v.mUnk_08 == t || v.mUnk_09 == t) && func_02079fbc(k) != 0) {
                mUnk_7fca[j] = k;
                mUnk_81a2 = mUnk_81a2 + 1;
                break;
            }
        }
        if (k >= 214) {
            break;
        }
    }
}

void MenuFile::func_0207a6c8(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::func_0207a728(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::func_0207a788(Unk0207e554F *a) {
    u16 k = 0;
    s32 j = 0;
    u16 v;
    for (; j < 214; j++) {
        while (k <= 214) {
            v = func_0207a8c0(a, k);
            k = k + 1;
            if (v != 0) {
                if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                    mUnk_7fca[j] = v;
                    mUnk_81a2 = mUnk_81a2 + 1;
                    break;
                }
            } else {
                k = 215;
            }
        }
        if (k > 214) {
            break;
        }
    }
}

void MenuFile::func_0207a7f4(Unk0207e554F *a) {
    s32 r = mUnk_7150.mUnk_0c;
    u16 k = 0;
    s32 j;
    u16 v;
    switch (mUnk_817c) {
        case 46:
            for (j = 0; j < 213; j++) {
                while (k < 214) {
                    k = k + 1;
                    if (r != 0) {
                        if (func_0207a018(k) != 0 || func_02079fbc(k) != 0) {
                            r = r - 1;
                        }
                        mUnk_7fca[j] = k;
                        mUnk_81a2 = mUnk_81a2 + 1;
                        break;
                    }
                }
                if (k >= 214) {
                    break;
                }
            }
            break;
        case 47:
            for (j = 0; j < 213; j++) {
                while (k <= 214) {
                    v = func_0207a8c0(a, k);
                    k = k + 1;
                    if (func_0207a018(v) != 0 || func_02079fbc(v) != 0) {
                        mUnk_7fca[j] = v;
                        mUnk_81a2 = mUnk_81a2 + 1;
                        break;
                    }
                }
                if (k >= 214) {
                    break;
                }
            }
            break;
    }
}

u16 MenuFile::func_0207a8c0(Unk0207e554F *a, u16 b) {
    switch (mUnk_817c) {
        case 49:
            return a[b].mUnk_06;
        case 50:
            return a[b].mUnk_04;
        case 51:
            return a[b].mUnk_02;
        case 52:
            return a[b].mUnk_00;
        case 48:
            return a[b].mUnk_08;
        case 1:
            return a[b].mUnk_0a;
        case 2:
            return a[b].mUnk_0c;
        case 3:
            return a[b].mUnk_0e;
        case 4:
            return a[b].mUnk_10;
        case 5:
            return a[b].mUnk_12;
        case 6:
            return a[b].mUnk_14;
        case 7:
            return a[b].mUnk_16;
        case 8:
            return a[b].mUnk_18;
        case 9:
            return a[b].mUnk_1a;
        case 0:
        default:
            return 0;
    }
}

void MenuFile::func_0207a9a0() {
    Unk020b4f84 u;
    FSFile f;
    void *n;
    Unk0207e554F *p;
    if (mUnk_8178 == 0) {
        return;
    }
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_8178 < 11) {
        func_020b45b8(&f, "menu/pokemon_sort.dat");
        n = func_020b20e8(func_0207a9a0_inline(&f, 1));
        func_020b44a0(&f, n, 0);
        DC_FlushRange(n, func_020b4554(&f));
        func_020b5148(&u, n, func_020b4554(&f));
        p = (Unk0207e554F *) func_020b4fb0(&u, "pokemon_sort");
    } else {
        func_020b45b8(&f, "menu/yakumono_sort.dat");
        n = func_020b20e8(func_0207a9a0_inline(&f, 1));
        func_020b44a0(&f, n, 0);
        DC_FlushRange(n, func_020b4554(&f));
        func_020b5148(&u, n, func_020b4554(&f));
        p = (Unk0207e554F *) func_020b4fb0(&u, "yakumono_sort");
    }
    MI_CpuFill8(mUnk_7fca, 0, 0x1ac);
    mUnk_81a0 = 0;
    mUnk_81a2 = 0;
    mUnk_81a4 = 0;
    switch (mUnk_8178) {
        case 1:
            func_0207a7f4(p);
            break;
        case 2:
            func_0207a788(p);
            break;
        case 8:
            func_0207a728(p);
            break;
        case 9:
            func_0207a6c8(p);
            break;
        case 3:
            func_0207a630();
            break;
        case 6:
            func_0207a524();
            break;
        case 7:
            func_0207a418();
            break;
        case 10:
            func_0207a3ac(p);
            break;
        case 12:
            func_0207a350();
            break;
        case 13:
            func_0207a2e4(p);
            break;
        case 15:
            func_0207a1a8();
            break;
        case 16:
            func_0207a148(p);
            break;
        case 17:
            func_0207a0e8(p);
            break;
    }
    func_020b20b0(n);
    if (func_02079dd8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuFile::func_0207ab7c(s32 a) {
    if (mUnk_7150.mUnk_14 == 0 && a == 10) {
        mUnk_81a5 = 0;
    }
    if (func_02083c0c(&mUnk_7150, a) != 0) {
        mUnk_81ae = 1;
    }
    func_0207a9a0();
    func_0207acdc();
    func_02078c98(1);
}

void MenuFile::func_0207abcc(s32 a, s32 b, s32 c, s32 d, s32 e) {
    mUnk_8180 = 5;
    mUnk_8184 = a;
    mUnk_818c = b;
    if (d != 0) {
        mUnk_8178 = d;
        data_020f4724->mUnk_2d4 = d;
    }
    if (e != 0) {
        mUnk_817c = e;
        data_020f4724->mUnk_2d8 = e;
    }
    switch (c) {
        case 0:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
            break;
        case 1:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(30);
            break;
        case 2:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(31);
            break;
        case 3:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(32);
            break;
        case 4:
            OFFSET_PTR(Unk0207e554G, this, 4)->func_v2(36);
            break;
    }
}

void MenuFile::func_0207ac7c(s32 a) {
    s32 b;
    s32 c;
    s32 i;
    if (a > 0) {
        b = mUnk_81a2;
        for (i = 0; i < a; i++) {
            c = mUnk_81a0 + 8;
            if (c > b) {
                break;
            }
            mUnk_81a0++;
            if (c == b) {
                break;
            }
            if (mUnk_7fca[c] == 0) {
                break;
            }
        }
    } else if (a < 0) {
        mUnk_81a0 = mUnk_81a0 + a;
        if (mUnk_81a0 < 0) {
            mUnk_81a0 = 0;
        }
    }
}
#pragma thumb off

#pragma thumb on

static inline s32 func_0207932c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk02096248B *func_0207932c_inline3(UnkStruct_020e89dc *e) {
    FSFile f;
    u32 n;
    const char *u;
    s32 s;
    Unk02096248B *r = (Unk02096248B *) ::operator new(12);
    if (r != 0) {
        u8 a = e->mUnk_0d;
        s = e->mUnk_08;
        u = e->mUnk_04;
        r->mUnk_08 = e->mUnk_0c;
        r->mUnk_09 = a;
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
        if (func_0207932c_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    return r;
}

static inline Unk020f4fd0 *func_0207932c_inline2() {
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    UnkStruct_020e89dc *h;
    s32 i;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        g->mUnk_00 = func_0207932c_inline3(e);
    }
    return g;
}

void MenuFile::func_0207932c(s32 a) {
    u16 *r = (u16 *) func_020b20e8(200);
    u16 t = 125;
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    u32 b = v.mUnk_02;
    Unk020f4fd0 *g;
    u16 *p;
    void *w;
    s32 x;
    s32 y;
    if (mUnk_81a5 != 0) {
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        g = func_0207932c_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        func_02096608(&mUnk_3f90, 2, 3, 1);
        mUnk_3f90.mUnk_00 &= ~2;
        func_020965f8(&mUnk_3f90, 2, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        if (func_02079fbc(a) == 0) {
            x = func_02090248(0, r, 0xd40070, 0);
        } else {
            x = func_0209026c(
                0, r, b == 0xd5 ? func_02097fc4(data_020f474c, b, mUnk_81ac) : func_02097fc4(data_020f474c, b, 0), 0);
        }
        func_02090248(x, r, 0xd4002d, 1);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0xfa0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_020965f8(&mUnk_3f90, 2, 0);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40077);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
        } else {
            u16 c = v.mUnk_04;
            y = func_02090248(func_020900d4(0, r, c / 100, 0), r, 0xd40089, 0);
            func_02090248(func_020901d4(y, r, c % 100, 2, 1, 0), r, 0xd4008a, 1);
        }
        mUnk_3f90.mUnk_0b = 40;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x13a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_020965f8(&mUnk_3f90, 2, 0);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40078);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            x = func_02090248(0, r, 0xd40070, 0);
        } else {
            u16 d = v.mUnk_06;
            y = func_02090248(func_020900d4(0, r, d / 10, 0), r, 0xd4006d, 0);
            x = func_020901d4(y, r, d % 10, 1, 1, 0);
        }
        func_02090248(x, r, 0xd4006f, 1);
        mUnk_3f90.mUnk_0b = 40;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x17a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40074);
        func_020965c8(&mUnk_3f90, p);
        mUnk_3f90.mUnk_0b = 40;
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
            func_020965c8(&mUnk_3f90, r);
        } else {
            u8 q = v.mUnk_09;
            u8 o = v.mUnk_08;
            if (o == q) {
                func_02090248(0, r, data_020e94d0[o], 1);
                func_020965c8(&mUnk_3f90, r);
            } else {
                mUnk_3f90.mUnk_00 &= ~2;
                x = func_02090248(0, r, data_020e94d0[o], 0);
                x = func_02090248(x, r, 0xd40072, 0);
                func_02090248(x, r, data_020e94d0[q], 1);
                func_020965c8(&mUnk_3f90, r);
                mUnk_3f90.mUnk_00 &= ~2;
            }
        }
        func_02096608(&mUnk_3f90, 2, 3, 1);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x1ba0, mUnk_3f90.mUnk_08);
        t += 0x80;
    } else {
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        g = func_0207932c_inline2();
        func_02096468(&mUnk_3f90, g->mUnk_00);
        func_02096608(&mUnk_3f90, 2, 3, 1);
        mUnk_3f90.mUnk_00 &= ~2;
        func_020965f8(&mUnk_3f90, 2, 0);
        func_020965e8(&mUnk_3f90, 0, 3);
        x = func_02090248(0, r, 0xd40073, 0);
        x = func_02090248(x, r, 0xd4007e, 0);
        func_020901d4(x, r, a, 3, 1, 1);
        func_02096524(&mUnk_3f90);
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0xfa0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40079);
        func_020965c8(&mUnk_3f90, p);
        mUnk_3f90.mUnk_0b = 75;
        if (func_02079fbc(a) == 0) {
            p = func_02097f74(data_020f474c, 22, 0xd40070);
            func_020965c8(&mUnk_3f90, p);
        } else {
            p = func_02097f74(data_020f474c, 22, data_020e94d0[data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_02]);
            func_020965c8(&mUnk_3f90, p);
        }
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x13a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40075);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            mUnk_3f90.mUnk_0b = 75;
            p = func_02097f74(data_020f474c, 22, 0xd40070);
            func_020965c8(&mUnk_3f90, p);
        } else if (data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_2c->mUnk_08 == 0) {
            mUnk_3f90.mUnk_0b = 75;
            p = func_02097f74(data_020f474c, 22, 0xd40056);
            func_020965c8(&mUnk_3f90, p);
        }
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x17a0, mUnk_3f90.mUnk_08);
        func_02096610(&mUnk_3f90, 16, 2, &mUnk_0050);
        func_02096524(&mUnk_3f90);
        p = func_02097f74(data_020f474c, 22, 0xd40076);
        func_020965c8(&mUnk_3f90, p);
        if (func_02079fbc(a) == 0) {
            func_02090248(0, r, 0xd40070, 1);
        } else if (v.mUnk_00 != 0) {
            func_02090248(0, r, data_020e9560[data_020f398c->mUnk_00[v.mUnk_00].mUnk_00->mUnk_30->mUnk_0c], 1);
        } else {
            func_0209026c(0, r, data_020e8548, 1);
        }
        mUnk_3f90.mUnk_0b = 75;
        func_020965c8(&mUnk_3f90, r);
        DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
        func_020c4af4(mUnk_3f90.mUnk_04, 0x1ba0, mUnk_3f90.mUnk_08);
        t += 0x80;
    }
    func_02096610(&mUnk_3f90, 10, 2, &mUnk_0050);
    func_02096524(&mUnk_3f90);
    if (func_0207a018(a) != 0 || func_02079fbc(a) != 0) {
        if (b == 0xd5) {
            func_02096594(&mUnk_3f90, func_02098000(data_020f474c, b, mUnk_81ac));
        } else {
            func_02096594(&mUnk_3f90, func_02098000(data_020f474c, b, 0));
        }
    } else {
        func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40070));
    }
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, t << 5, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 15, 2, &mUnk_0050);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd4007f));
    func_020901d4(0, r, mUnk_7150.mUnk_10, 3, 0, 1);
    mUnk_3f90.mUnk_0b = 80;
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x20,
                  mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 28, 5, &mUnk_0050);
    if (func_02079fbc(a) == 0) {
        p = func_02097f74(data_020f474c, 22, 0xd40070);
    } else {
        p = func_02097f74(data_020f474c, 20, b);
    }
    func_020965f8(&mUnk_3f90, 2, 3);
    func_020965e8(&mUnk_3f90, 0, 5);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, p);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x3e0,
                  mUnk_3f90.mUnk_08);
    func_020b20b0(r);
}

#pragma thumb off

#pragma thumb on

static inline s32 func_02078df0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02078df0_inline2() {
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
        e = data_020e89dc;
        for (i = 0; i < 1; i++) {
            h = &data_020e89dc[i];
            if (h->mUnk_00 == 0) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            u8 a = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = a;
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
            if (func_02078df0_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

void MenuFile::func_02078df0(u16 a) {
    u16 *r = (u16 *) func_020b20e8(200);
    Unk0207e554B v = mUnk_7150.mUnk_08[a];
    Unk020f4fd0 *g;
    u16 *t;
    void *w;
    func_02096610(&mUnk_3f90, 14, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40004));
    func_020964f8(&mUnk_3f90);
    func_02096594(&mUnk_3f90, func_02097f74(data_020f474c, 22, 0xd40005));
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x1060, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 14, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, data_020e8548);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x13e0, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 13, 2, &mUnk_0050);
    g = func_02078df0_inline2();
    func_02096468(&mUnk_3f90, g->mUnk_00);
    func_02096608(&mUnk_3f90, 2, 3, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_020965f8(&mUnk_3f90, 2, 0);
    func_020965e8(&mUnk_3f90, 0, 3);
    t = func_02097f74(data_020f474c, 1, data_020f4734->mUnk_04[v.mUnk_00].mUnk_04);
    func_02096524(&mUnk_3f90);
    func_02096594(&mUnk_3f90, t);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    func_020c4af4(mUnk_3f90.mUnk_04, 0x1760, mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 15, 2, &mUnk_0050);
    func_020901d4(func_02090248(0, r, 0xd4007f, 0), r, mUnk_7150.mUnk_10, 2, 0, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096608(&mUnk_3f90, 2, 4, 1);
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, r);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x20,
                  mUnk_3f90.mUnk_08);
    func_02096610(&mUnk_3f90, 28, 5, &mUnk_0050);
    func_020965f8(&mUnk_3f90, 2, 3);
    func_020965e8(&mUnk_3f90, 0, 5);
    t = func_02097f74(data_020f474c, 2, data_020f4734->mUnk_04[v.mUnk_00].mUnk_1c);
    func_02096608(&mUnk_3f90, 2, 4, 1);
    mUnk_3f90.mUnk_00 &= ~2;
    func_02096524(&mUnk_3f90);
    func_020965c8(&mUnk_3f90, t);
    DC_FlushRange(mUnk_3f90.mUnk_04, mUnk_3f90.mUnk_08);
    w = mUnk_3f90.mUnk_04;
    func_020c4bc4(w, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &mUnk_703c)) + 0x3e0,
                  mUnk_3f90.mUnk_08);
    func_020b20b0(r);
}
#pragma thumb off

#pragma thumb on

CaptureWinObj::~CaptureWinObj() {
    if (mUnk_04 != 0) {
        delete (Unk0207890cB *) mUnk_04;
    }
    if (mUnk_08 != 0) {
        func_020b20b0(mUnk_08);
    }
}

CaptureWinObj::CaptureWinObj(s16 a, s16 b)
    : mUnk_04(0), mUnk_08(0), mUnk_0c(0), mUnk_0e(a), mUnk_10(b), mUnk_12(0), mUnk_14(0), mUnk_16(0), mUnk_18(0),
      mUnk_1a(0) {}

void MenuFile::func_020789b4() {
    u16 a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    s32 c;
    s32 d;
    s32 e;
    if (mUnk_7150.mUnk_14 != 0) {
        Unk0207e554C v = mUnk_7150.mUnk_04[a];
        u32 b = v.mUnk_00;
        s32 i;
        for (i = 0; i < 3; i++) {
            func_02029f5c(mUnk_7144[i], 1);
        }
        if (mUnk_81a5 == 0 && b != 0) {
            c = func_0208cc4c(this, data_020f398c->mUnk_00[b].mUnk_00->mUnk_2c->mUnk_08);
            d = func_0202c408(data_020f398c, b);
            if (c != -1) {
                if (func_02079fbc(a) == 1) {
                    e = 0;
                    for (i = 0; i < d; i++) {
                        func_02029f10(mUnk_7144[i], i * 16 + 194 - mUnk_8194, 88);
                        func_0202a148(mUnk_7144[i], c);
                        func_02029f5c(mUnk_7144[i], e);
                    }
                }
            }
        }
        mUnk_81af = 1;
    } else {
        mUnk_81af = 0;
    }
}

enum Unk02078ac0A { Unk02078ac0A_0 };

void MenuFile::func_02078ac0() {
    u16 a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    Unk0207e554C v = mUnk_7150.mUnk_04[a];
    Unk02078ac0A g = (Unk02078ac0A) v.mUnk_00;
    u16 c = v.mUnk_02;
    if (g != 0 && (func_0207a018(a) != 0 || func_02079fbc(a) != 0)) {
        if (c == 213) {
            func_02070318(data_020f4724, mUnk_81ac);
            mUnk_81ac = mUnk_81ac + 1;
            if (mUnk_81ac == 4) {
                mUnk_81ac = 0;
            }
        } else {
            func_02070578(data_020f4724, c, 0);
        }
    } else {
        func_0207018c(data_020f4724, 1);
    }
}

void MenuFile::func_02078b74() {
    s32 i;
    u16 a;
    if (mUnk_81af != 0) {
        if (mUnk_81a5 == 0) {
            for (i = 0; i < 3; i++) {
                func_02029f10(mUnk_7144[i], i * 16 + 194 - mUnk_8194, 88);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            func_02029f10(mUnk_7144[i], i * 40 + 144 - mUnk_8194, 72);
        }
    }
    a = mUnk_7fca[mUnk_81a0 + mUnk_81a4];
    if (mUnk_7150.mUnk_14 != 0) {
        Unk0207e554C v = mUnk_7150.mUnk_04[a];
        func_020701d0(data_020f4724, (v.mUnk_0a + 67 - mUnk_8194) & 0x1ff, v.mUnk_0c + 112);
    } else {
        Unk0207e554B v = mUnk_7150.mUnk_08[a];
        func_020701d0(data_020f4724, (v.mUnk_04 + 63 - mUnk_8194) & 0x1ff, v.mUnk_06 + 106);
    }
}

void MenuFile::func_02078c98(u8 a) {
    if (mUnk_81a6 == 0) {
        mUnk_81a6 = a;
        mUnk_7168.mUnk_0e4c = 4;
        mUnk_7168.mUnk_0e50 = 4;
        mUnk_7168.mUnk_0e52 = 0;
        func_02065ccc(data_020f458c, 16);
    }
}

void MenuFile::func_02078cdc() {
    switch (mUnk_81a6) {
        case 1:
            mUnk_8194 -= 64;
            if (mUnk_8194 <= 0) {
                mUnk_8194 += 512;
            }
            if (mUnk_8194 < 256) {
                mUnk_8194 = 256;
                mUnk_81a6 = 3;
                func_02079dd8();
            }
            break;
        case 4:
            mUnk_8194 -= 64;
            if (mUnk_8194 <= 0) {
                mUnk_8194 += 512;
            }
            if (mUnk_8194 < 256) {
                mUnk_8194 = 256;
                mUnk_81a6 = 5;
            }
            break;
        case 3:
            func_02079d88();
            func_020789b4();
            func_02078ac0();
            mUnk_81a6 = 2;
            mUnk_7168.mUnk_0e4c = 3;
            mUnk_7168.mUnk_0e50 = 4;
            mUnk_7168.mUnk_0e52 = 0;
            func_02065c30(data_020f458c, 16);
            break;
        case 2:
            mUnk_8194 -= 64;
            if (mUnk_8194 < 0) {
                mUnk_8194 = 0;
                mUnk_81a6 = 0;
                mUnk_81ae = 0;
            }
            break;
        case 5:
            break;
    }
    func_020b66c8(data_020f5008, 128, mUnk_8194 & 0x1ff, 0);
}
#pragma thumb off

#pragma thumb on

static inline u32 func_02077398_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

static inline s32 func_02077398_inline2(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

s32 MenuCapture::func_v2() {
    Unk02077694C *t = (Unk02077694C *) this;
    s32 a;
    func_0208ea0c(&t->mUnk_3cd8);
    func_0208ea0c(&t->mUnk_3d48);
    t->mUnk_3c34.func_02078718();
    t->mUnk_3c5c.func_02078718();
    t->mUnk_3c94.func_02078718();
    t->mUnk_3cc6 += 1;
    if (t->mUnk_3cc6 >= 15) {
        t->mUnk_3cc6 = 0;
        t->mUnk_3cc7 += 1;
        if (t->mUnk_3cc7 >= 16) {
            t->mUnk_3cc7 = 0;
        }
        func_0202b638((Unk0202ba08 *) &t->mUnk_3bc8, 5, *t->mUnk_3c2c + (t->mUnk_3cc7 << 5), 32);
    }
    func_02076424(this);
    switch (t->mUnk_3dc4) {
        case 0:
            func_02076984(this);
            func_0207675c(this);
            if (func_020193c8(&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]], 12) == 0) {
                mUnk_0014.mUnk_1f = 0;
            }
            func_0208cc78((MenuClearChecker *) this, 10);
            t->mUnk_3dc4 = 1;
        case 1:
            func_02076adc(this);
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) != 0) {
                a = func_v9(data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                t->mUnk_3dbc = a;
                switch (t->mUnk_3dbc) {
                    case 19:
                    case 21:
                    case 23:
                    case 24:
                        data_020f18c8->vfunc_80(0);
                        func_0208e938(&t->mUnk_3cd8, (s8) (u8) t->mUnk_3dbc, 5, 5, 2, 4, 4);
                        t->mUnk_3dc4 = 2;
                        func_0208cca4(this, 0, 1, 8, 0);
                        t->mUnk_3dc0 = 16;
                        func_02065d68(data_020f458c, 16, 11, 5, 127);
                        func_02065ccc(data_020f458c, 16);
                        break;
                    case 18:
                    case 22:
                        t->mUnk_3dc4 = 2;
                        func_0208e938(&t->mUnk_3cd8, (s8) (u8) t->mUnk_3dbc, 4, 4, 2, 10, 5);
                        data_020f18c8->vfunc_81(0);
                        break;
                    case 20:
                        break;
                }
                if (func_v18() != 0) {
                    a = func_0208ea70(&t->mUnk_3d48, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                    if (a == 34) {
                        t->mUnk_3db8 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(35);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                    }
                }
                a = func_0208ea70(&t->mUnk_3d48, data_020f1878->mUnk_1c.mUnk_02, data_020f1878->mUnk_1c.mUnk_04);
                switch (a) {
                    case 14:
                        t->mUnk_3db8 = 0;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(36);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                        break;
                    case 15:
                        t->mUnk_3db8 = 1;
                        OFFSET_PTR(UnkStruct_020b7ac8, this, 4)->func_v2(37);
                        func_0208e938(&t->mUnk_3d48, (s8) (u8) a, 6, 6, 2, 10, 5);
                        break;
                }
            }
            break;
        case 2:
            if (func_v5() != 0) {
                if (t->mUnk_3dc0 != 0) {
                    return t->mUnk_3dc0;
                }
            }
            break;
    }
    return 20;
}

MenuCapture::~MenuCapture() {
    Unk02077694C *t = (Unk02077694C *) this;
    func_0207018c(data_020f4724, 1);
    func_020701e4(data_020f4724);
    if (t->mUnk_3c20 != 0) {
        func_020b20b0(t->mUnk_3c20);
    }
    if (t->mUnk_3c1c != 0) {
        func_020b20b0(t->mUnk_3c1c);
    }
    if (t->mUnk_3c18 != 0) {
        func_020b20b0(t->mUnk_3c18);
    }
    if (t->mUnk_3b68 != 0) {
        func_020b20b0(t->mUnk_3b68);
    }
    if (t->mUnk_3b70 != 0) {
        func_020b20b0(t->mUnk_3b70);
    }
    if (t->mUnk_3b74 != 0) {
        func_020b20b0(t->mUnk_3b74);
    }
    if (t->mUnk_3b6c != 0) {
        func_020b20b0(t->mUnk_3b6c);
    }
    func_020b66c8(data_020f5008, 127, 0, 4);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
}

MenuCapture::MenuCapture(s32 *a)
    : MenuBase(*(Unk020737c8D *) a), mUnk_3b68(0), mUnk_3b6c(0), mUnk_3b70(0), mUnk_3b74(0), mUnk_3b78(0), mUnk_3ba0(0),
      mUnk_3bc8(0), mUnk_3bf0(0), mUnk_3c18(0), mUnk_3c1c(0), mUnk_3c20(0), mUnk_3c24(0), mUnk_3c28(0), mUnk_3c2c(0),
      mUnk_3c30(0), mUnk_3c34(80, -28), mUnk_3c5c(0x138, 127), mUnk_3c94(0x138, 47), mUnk_3cc4(0), mUnk_3cc6(15),
      mUnk_3cc7(0), mUnk_3cc8(0), mUnk_3cc9(0), mUnk_3cca(0), mUnk_3ccc(0), mUnk_3cce(0), mUnk_3cd0(0), mUnk_3cd2(0),
      mUnk_3cd4(0), mUnk_3cd6(0), mUnk_3cd8(0, 3), mUnk_3d48(0, 2), mUnk_3db8(-1), mUnk_3dbc(-1), mUnk_3dc0(0),
      mUnk_3dc4(0), mUnk_3dc5(0) {
    Unk020b4f84 c;
    FSFile d;
    Unk0202ba08B *e;
    mUnk_3c34.func_020784ec();
    mUnk_3c5c.func_020782a0();
    mUnk_3c94.func_02077f80();
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020200cc(this, 22);
    func_020b66c8(data_020f5008, 128, 0, 0);
    func_020b66c8(data_020f5008, 129, 0, 0);
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 2;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 1;
    func_020b45b8(&d, "menubg/menu_capture1.dat");
    mUnk_3b6c = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, mUnk_3b6c, 0);
    DC_FlushRange(mUnk_3b6c, func_020b4554(&d));
    func_020b5148(&c, mUnk_3b6c, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_capture1Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_3ba0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_3ba0, &mUnk_1b68);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3ba0, 4, 0x4000, 32, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_3ba0, e, 4, 0, 0);
    func_020b45b8(&d, "menubg/menu_capture3.dat");
    mUnk_3b70 = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, mUnk_3b70, 0);
    DC_FlushRange(mUnk_3b70, func_020b4554(&d));
    func_020b5148(&c, mUnk_3b70, func_020b4554(&d));
    e = (Unk0202ba08B *) func_020b4fb0(&c, "menu_capture3Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_3bc8, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_3bc8, &mUnk_2368);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3bc8, 5, 0x2400, 0x60, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_3bc8, e, 5, 0, 0);
    func_020b45b8(&d, "menubg/menu_capture2.dat");
    mUnk_3b74 = func_020b20e8(func_02077398_inline(&d, 1));
    func_020b44a0(&d, mUnk_3b74, 0);
    DC_FlushRange(mUnk_3b74, func_020b4554(&d));
    func_020b5148(&c, mUnk_3b74, func_020b4554(&d));
    mUnk_3c24 = (Unk0202ba08B *) func_020b4fb0(&c, "menu_capture2Desc");
    func_0202b6f4((Unk0202ba08 *) &mUnk_3bf0, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_3bf0, &mUnk_3368);
    func_0202b5c8((Unk0202ba08 *) &mUnk_3bf0, 6, 0x1c00, 0x40, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_3bf0, mUnk_3c24, 6, 0, 0);
    func_020b45b8(&d, data_020e8580);
    mUnk_3c20 = func_020b20e8(func_02077398_inline(&d, 1));
    if (a[5] != 0) {
        func_02076dd0(this, a[6], a[5], 0);
        func_0207675c(this);
    } else {
        func_020765e0(this, 0);
        func_02076508(this, 0);
    }
    func_02065b6c((s32) data_020f458c, 16, 2);
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void CaptureExpWinObj::func_v4() {
    if (mUnk_2c == 0) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_28, 32);
    } else if (mUnk_2c == 60) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 62) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 64, 32);
    } else if (mUnk_2c == 64) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 66) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_28, 32);
    } else if (mUnk_2c == 68) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 70) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 64, 32);
    } else if (mUnk_2c == 72) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_28 + 32, 32);
    } else if (mUnk_2c == 74) {
        mUnk_2c = -1;
    }
    mUnk_2c = mUnk_2c + 1;
}

void CaptureExpWinObj::func_v3() {
    func_02029f10(mUnk_20, -64, -200);
}

void CaptureExpWinObj::func_v2() {
    func_02029f10(mUnk_20, 200, 47);
    mUnk_2c = 0;
}

void CaptureExpWinObj::func_02077f08(s32 a, s32 b, s32 c, s32 d, u8 e) {
    switch (d) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            return;
        case 5:
        case 6:
        case 10:
            func_0202a148(mUnk_20, 4);
            break;
        case 2:
        case 3:
        case 4:
        case 12:
            func_0202a148(mUnk_20, 0);
            break;
        case 1:
        case 7:
        case 9:
        case 13:
            func_0202a148(mUnk_20, 1);
            break;
    }
    func_020786ec(a, b, c, e);
}

void CaptureExpWinObj::func_02077f80() {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020785fc("menu/menu_capwin2.dat");
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_1c == 0) {
        func_020b45b8(&d, "menu/menu_capicon.dat");
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_20 = new Obj(0x60);
        func_0202a088(mUnk_20, e, 3, 1);
        func_02029ee4(mUnk_20, 0);
        func_02029f10(mUnk_20, -64, -200);
        func_02029f5c(mUnk_20, 0);
        func_02029f1c(mUnk_20, 1);
    }
    if (mUnk_24 == 0) {
        func_020b45b8(&d, "menubg/menu_capwin2_paPalt.dat");
        mUnk_24 = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_24, 0);
        DC_FlushRange(mUnk_24, func_020b4554(&d));
        func_020b5148(&c, mUnk_24, func_020b4554(&d));
        mUnk_28 = (void **) func_020b4f84(&c, 0);
    }
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

CaptureExpWinObj::~CaptureExpWinObj() {
    Obj *p = mUnk_20;
    if (p != 0) {
        if (p != 0) {
            p->vfunc_04();
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
    if (mUnk_24 != 0) {
        func_020b20b0(mUnk_24);
    }
}

CaptureExpWinObj::CaptureExpWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = 0;
    mUnk_2c = 0;
}

void CaptureTimeWinObj::func_02078150(u32 a) {
    mUnk_34 = a;
}

enum Unk02078154A { Unk02078154A_0 };

void CaptureTimeWinObj::func_02078154() {
    Unk02078154A b;
    s32 a;
    a = mUnk_16;
    b = (Unk02078154A) mUnk_18;
    func_0202a148(mUnk_20[0], mUnk_34 / 600 % 10);
    b = (Unk02078154A) (b + 125);
    func_02029f10(mUnk_20[0], a + 166, b);
    func_0202a148(mUnk_20[1], mUnk_34 / 60 % 10);
    func_02029f10(mUnk_20[1], a + 182, b);
    func_0202a148(mUnk_20[2], 10);
    func_02029f10(mUnk_20[2], a + 197, b);
    func_0202a148(mUnk_20[3], mUnk_34 % 60 * 100 / 600 + 11);
    func_02029f10(mUnk_20[3], a + 205, b);
    func_0202a148(mUnk_20[4], mUnk_34 % 60 * 100 / 60 % 10 + 11);
    func_02029f10(mUnk_20[4], a + 219, b);
}

void CaptureTimeWinObj::func_v4() {
    func_02078154();
}

void CaptureTimeWinObj::func_v3() {
    for (s32 i = 0; i < 5; i++) {
        func_02029f5c(mUnk_20[i], 1);
    }
}

void CaptureTimeWinObj::func_02078238(s32 a, s32 b, s32 c, u32 d, u8 e) {
    switch (d) {
        case 0:
        case 8:
        case 11:
        case 14:
        case 15:
        case 17:
        case 18:
            return;
        default:
            func_020786ec(a, b, c, e);
            break;
    }
}

void CaptureTimeWinObj::func_v2() {
    func_02078154();
    for (s32 i = 0; i < 5; i++) {
        func_02029f5c(mUnk_20[i], 0);
    }
}

void CaptureTimeWinObj::func_020782a0() {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020785fc("menu/menu_capwin3.dat");
    if (mUnk_1c == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, "menu/menu_capture.dat");
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_20[0] = new Obj(0x20);
        func_0202a088(mUnk_20[0], e, 1, 1);
        func_02029ee4(mUnk_20[0], 0);
        func_02029f5c(mUnk_20[0], 1);
        for (s32 i = 1; i < 5; i++) {
            mUnk_20[i] = new Obj(*mUnk_20[0]);
        }
        if (func_02077398_inline2(&d)) {
            FS_CloseFile(&d);
        }
    }
}

CaptureTimeWinObj::~CaptureTimeWinObj() {
    for (s32 i = 0; i < 5; i++) {
        Obj *p = mUnk_20[i];
        if (p != 0) {
            if (p != 0) {
                p->vfunc_04();
            }
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

CaptureTimeWinObj::CaptureTimeWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_34 = 0;
}

void CaptureNameWinObj::func_v3() {}

void CaptureNameWinObj::func_v2() {
    mUnk_24 = 0;
}

void CaptureNameWinObj::func_v4() {
    if (mUnk_24 == 0) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_20, 32);
    } else if (mUnk_24 == 60) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 62) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 64, 32);
    } else if (mUnk_24 == 64) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 66) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, *mUnk_20, 32);
    } else if (mUnk_24 == 68) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 70) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 64, 32);
    } else if (mUnk_24 == 72) {
        func_02029ab4((Unk02029ab4 *) mUnk_04, (u8 *) *mUnk_20 + 32, 32);
    } else if (mUnk_24 == 74) {
        mUnk_24 = -1;
    }
    mUnk_24 = mUnk_24 + 1;
}

void CaptureNameWinObj::func_020784ec() {
    Unk020b4f84 c;
    FSFile d;
    func_020785fc("menu/menu_capwin1.dat");
    if (mUnk_1c == 0) {
        func_020b5124(&c);
        func_020cbe2c(&d);
        func_020b45b8(&d, "menubg/menu_capwin1_paPalt.dat");
        mUnk_1c = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_1c, 0);
        DC_FlushRange(mUnk_1c, func_020b4554(&d));
        func_020b5148(&c, mUnk_1c, func_020b4554(&d));
        mUnk_20 = (void **) func_020b4f84(&c, 0);
        if (func_02077398_inline2(&d)) {
            FS_CloseFile(&d);
        }
    }
}

CaptureNameWinObj::~CaptureNameWinObj() {
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
}

CaptureNameWinObj::CaptureNameWinObj(s16 a, s16 b) : CaptureWinObj(a, b) {
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
}

void CaptureWinObj::func_020785e4(s32 a, s32 b, s32 c) {
    mUnk_0c = a;
    if (b != -1) {
        mUnk_12 = b;
    }
    if (c != -1) {
        mUnk_14 = c;
    }
}

void CaptureWinObj::func_020785fc(const char *a) {
    Unk020b4f84 c;
    FSFile d;
    s32 e;
    func_020b5124(&c);
    func_020cbe2c(&d);
    if (mUnk_08 == 0) {
        func_020b45b8(&d, a);
        mUnk_08 = func_020b20e8(func_02077398_inline(&d, 1));
        func_020b44a0(&d, mUnk_08, 0);
        DC_FlushRange(mUnk_08, func_020b4554(&d));
        func_020b5148(&c, mUnk_08, func_020b4554(&d));
        e = (s32) func_020b4f84(&c, 0);
        mUnk_04 = new Obj(0x1020);
        func_0202a088(mUnk_04, e, 2, 1);
        func_02029ee4(mUnk_04, 0);
        func_02029f10(mUnk_04, mUnk_0e, mUnk_10);
        func_02029f1c(mUnk_04, 1);
    }
    if (func_02077398_inline2(&d)) {
        FS_CloseFile(&d);
    }
}

void CaptureWinObj::func_020786c4(s32 a, s32 b) {
    mUnk_0c = 4;
    func_02029e84(mUnk_04);
    func_0202a148(mUnk_04, 2);
    func_v2();
    mUnk_0e = a;
    mUnk_10 = b;
}

void CaptureWinObj::func_020786ec(s32 a, s32 b, s32 c, u8 d) {
    if (d != 0) {
        func_020785e4(1, a, b);
        mUnk_1a = c;
    } else {
        func_020786c4(a, b);
    }
}

void CaptureWinObj::func_02078718() {
    Obj *p = mUnk_04;
    if (p != 0) {
        switch (mUnk_0c) {
            case 1:
                if (mUnk_1a != 0) {
                    mUnk_1a = mUnk_1a - 1;
                } else {
                    mUnk_0c = 2;
                    func_02029e84(mUnk_04);
                    func_0202a148(mUnk_04, 0);
                    mUnk_1a = 8;
                }
                break;
            case 2:
                if (mUnk_0e > mUnk_12) {
                    mUnk_0e = mUnk_0e - 16;
                    if (mUnk_0e < mUnk_12) {
                        mUnk_0e = mUnk_12;
                    }
                } else if (mUnk_0e < mUnk_12) {
                    mUnk_0e = mUnk_0e + 16;
                    if (mUnk_0e > mUnk_12) {
                        mUnk_0e = mUnk_12;
                    }
                }
                if (mUnk_10 > mUnk_14) {
                    mUnk_10 = mUnk_10 - 16;
                    if (mUnk_10 < mUnk_14) {
                        mUnk_10 = mUnk_14;
                    }
                } else if (mUnk_10 < mUnk_14) {
                    mUnk_10 = mUnk_10 + 16;
                    if (mUnk_10 > mUnk_14) {
                        mUnk_10 = mUnk_14;
                    }
                }
                if (mUnk_0e == mUnk_12 && mUnk_10 == mUnk_14) {
                    mUnk_1a = mUnk_1a - 1;
                    if (mUnk_1a == 0) {
                        mUnk_0c = 3;
                        func_02029e84(mUnk_04);
                        func_0202a148(mUnk_04, 1);
                    }
                }
                break;
            case 3:
                if (func_0202a074(p) != 0) {
                    func_020786c4(mUnk_0e, mUnk_10);
                }
                break;
            case 4:
                func_v4();
                break;
            case 5:
                mUnk_0c = 6;
                func_02029e84(mUnk_04);
                func_0202a148(mUnk_04, 3);
                func_v3();
                break;
            case 6:
                if (func_0202a074(p) != 0) {
                    mUnk_0c = 7;
                    func_02029e84(mUnk_04);
                    func_0202a148(mUnk_04, 0);
                    mUnk_1a = 8;
                }
                break;
            case 7:
                if (mUnk_1a != 0) {
                    mUnk_1a = mUnk_1a - 1;
                } else {
                    if (mUnk_0e > mUnk_12) {
                        mUnk_0e = mUnk_0e - 16;
                        if (mUnk_0e < mUnk_12) {
                            mUnk_0e = mUnk_12;
                        }
                    } else if (mUnk_0e < mUnk_12) {
                        mUnk_0e = mUnk_0e + 16;
                        if (mUnk_0e > mUnk_12) {
                            mUnk_0e = mUnk_12;
                        }
                    }
                    if (mUnk_10 > mUnk_14) {
                        mUnk_10 = mUnk_10 - 16;
                        if (mUnk_10 < mUnk_14) {
                            mUnk_10 = mUnk_14;
                        }
                    } else if (mUnk_10 < mUnk_14) {
                        mUnk_10 = mUnk_10 + 16;
                        if (mUnk_10 > mUnk_14) {
                            mUnk_10 = mUnk_14;
                        }
                    }
                    if (mUnk_0e == mUnk_12 && mUnk_10 == mUnk_14) {
                        mUnk_0c = 0;
                    }
                }
                break;
        }
        func_02029f10(mUnk_04, mUnk_0e + mUnk_16, mUnk_10 + mUnk_18);
    }
}
#pragma thumb off
