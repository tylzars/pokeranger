#include "main/code_020568dc.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "main/code_0206fd84.h"
#include "main/code_02003260.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20b0.h"

#pragma thumb on

static char data_020e7060[] = "header_mapcoll";

static inline s32 func_020569d0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk02003260X *func_020569d0_inline2(s32 a) {
    MapMgr *g = data_020f44bc;
    u32 b = 1 << a;
    s32 i;
    if (b != 0) {
        for (i = 0; i < 32; i++) {
            if ((b & 1) != 0) {
                return &g->mUnk_6f3c[i];
            }
            b >>= 1;
        }
    }
    return 0;
}

MapData::MapData(s32 a) {
    FSFile f;
    Unk020b4f84 *t;
    Unk02003260P *p;
    Unk02003260U *l;
    const u8 *q;
    const u8 *r;
    const u8 *w;
    const u8 *x;
    s32 i;
    s32 k;
    s32 n;
    s32 c;
    s32 d;
    s32 s8;
    s32 s1;
    s32 s10;
    s32 s14;
    s32 s18;
    s32 s1c;
    s32 s20;
    mUnk_04 = a;
    if (mUnk_04 < 0 || mUnk_04 >= 278) {
        mUnk_04 = 29;
    }
    if (mUnk_04 == 149 || mUnk_04 == 153) {
        mUnk_0008 = 1;
        mUnk_000c = 16;
    } else {
        mUnk_0008 = 1;
        mUnk_000c = 1;
    }
    p = &data_020f44bc->mUnk_6f38[mUnk_04];
    for (i = 0; i < 2; i++) {
        *(s32 *) ((u8 *) this + i * 24 + 0x318) = 0;
        *(s32 *) ((u8 *) this + i * 24 + 0x31c) = 0;
        *(s32 *) ((u8 *) this + i * 24 + 0x320) = 0;
    }
    func_020cbe2c(&f);
    func_020b45b8(&f, p->mUnk_00);
    mUnk_0310 = func_020b20e8((func_020b4554(&f) + 4) >> 2 << 2);
    func_020b44a0(&f, mUnk_0310, 0);
    DC_FlushRange(mUnk_0310, func_020b4554(&f));
    t = (Unk020b4f84 *) ::operator new(0x3c);
    if (t != 0) {
        n = func_020b4554(&f);
        void *v = mUnk_0310;
        func_020b5124(t);
        func_020b5148(t, v, n);
    }
    mUnk_0314 = t;
    for (i = 0; i < 32; i++) {
        Unk02003260V *v = &func_020569d0_inline2(i)->mUnk_0c;
        mUnk_0010[i].mUnk_00 = v->mUnk_00;
        mUnk_0010[i].mUnk_02 = v->mUnk_02;
        mUnk_0010[i].mUnk_04 = v->mUnk_04;
        mUnk_0010[i].mUnk_06 = v->mUnk_06;
        mUnk_0010[i].mUnk_08 = v->mUnk_08;
    }
    l = p->mUnk_20;
    if (l != 0) {
        for (i = 0; l[i].mUnk_00 != 0; i++) {
            u32 m = l[i].mUnk_00;
            s32 j;
            for (j = 0; j < 32; j++) {
                u32 t = m & 1;
                if (t != 0) {
                    mUnk_0010[j].mUnk_00 = l[i].mUnk_04.mUnk_00;
                    mUnk_0010[j].mUnk_02 = l[i].mUnk_04.mUnk_02;
                    mUnk_0010[j].mUnk_04 = l[i].mUnk_04.mUnk_04;
                    mUnk_0010[j].mUnk_06 = l[i].mUnk_04.mUnk_06;
                    mUnk_0010[j].mUnk_08 = l[i].mUnk_04.mUnk_08;
                    break;
                }
                m >>= 1;
            }
        }
    }
    mUnk_035c = (s32) func_020b4fb0(mUnk_0314, "anim_table");
    mUnk_0354 = func_020b4fb0(mUnk_0314, "arrow_mapcoll");
    if (mUnk_0354 != 0) {
        mUnk_0358 = *(s32 *) func_020b4fb0(mUnk_0314, "arrow_mapcoll_max");
    } else {
        mUnk_0358 = 0;
    }
    if (p->mUnk_0e == 1) {
        Unk020569d0B *b = (Unk020569d0B *) func_020b4fb0(mUnk_0314, "bmpdata");
        mUnk_0328 = 0;
        mUnk_032c = b->mUnk_04 << 1;
        c = b->mUnk_06 << 3;
        k = (b->mUnk_00 + 1) / c;
        c = (b->mUnk_02 + 1) / c;
        mUnk_031c = b->mUnk_08;
        mUnk_0320 = b->mUnk_0c;
        mUnk_0324 = (u32) b->mUnk_00 >> 3;
        mUnk_0326 = (u32) b->mUnk_02 >> 3;
        mUnk_0318 = (s32) func_020b20e8(b->mUnk_06 * (b->mUnk_06 * (k * c)) * 2);
        mUnk_0348 = k;
        mUnk_034a = c;
        mUnk_034c = b->mUnk_06;
        mUnk_0350 = (Unk020519ccS *) func_020b4fb0(mUnk_0314, data_020e7060);
    } else if (p->mUnk_0c == 1) {
        s32 *z = (s32 *) func_020b4fb0(mUnk_0314, "binsize");
        mUnk_0328 = z[0];
        mUnk_032c = z[1];
        mUnk_031c = (s32) func_020b4fb0(mUnk_0314, "map_cgx");
        mUnk_0320 = (s32) func_020b4fb0(mUnk_0314, "map_pal");
        u16 *h = (u16 *) func_020b4fb0(mUnk_0314, "map_scr");
        mUnk_0324 = h[0];
        mUnk_0326 = h[1];
        mUnk_0318 = (s32) (h + 2);
        z = (s32 *) func_020b4fb0(mUnk_0314, "binsize2");
        if (z != 0) {
            mUnk_0340 = z[0];
            mUnk_0344 = z[1];
            mUnk_0334 = (s32) func_020b4fb0(mUnk_0314, "map2_cgx");
            mUnk_0338 = (s32) func_020b4fb0(mUnk_0314, "map2_pal");
            h = (u16 *) func_020b4fb0(mUnk_0314, "map2_scr");
            mUnk_033c = h[0];
            mUnk_033e = h[1];
            mUnk_0330 = (s32) (h + 2);
        }
        mUnk_0348 = 0;
        mUnk_034a = 0;
        mUnk_034c = 0;
        mUnk_0350 = (Unk020519ccS *) func_020b4fb0(mUnk_0314, data_020e7060);
    } else {
        q = func_020b4fb0(mUnk_0314, "char");
        w = func_020b4fb0(mUnk_0314, "scrn");
        r = func_020b4fb0(mUnk_0314, "pltt");
        if (q != 0 && func_020d57d8(q, "NCCG", 4) == 0) {
            d = ((q[15] << 8) + q[14]);
            x = q + ((q[13] << 8) + q[12]);
            for (k = 0; k < d; k++) {
                if (func_020d57d8(x, "CHAR", 4) == 0) {
                    u32 b0 = (x[8] + ((x[9] << 8) + ((x[11] << 24) + (x[10] << 16))));
                    u32 b1 = (x[12] + ((x[13] << 8) + ((x[15] << 24) + (x[14] << 16))));
                    s8 = (s32) (x + 20);
                    if ((x[16] + ((x[17] << 8) + ((x[19] << 24) + (x[18] << 16)))) == 0) {
                        s1 = (b0 * b1) << 5;
                    } else {
                        s1 = (b0 * b1) << 6;
                    }
                    break;
                } else if (func_020d57d8(x, "ATTR", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                } else if (func_020d57d8(x, "LINK", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                } else if (func_020d57d8(x, "CMNT", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                } else if (func_020d57d8(x, "EXTR", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                }
            }
        }
        if (r != 0 && func_020d57d8(r, "NCCL", 4) == 0) {
            d = ((r[15] << 8) + r[14]);
            x = r + ((r[13] << 8) + r[12]);
            for (k = 0; k < d; k++) {
                if (func_020d57d8(x, "PALT", 4) == 0) {
                    u32 b1 = (x[12] + ((x[13] << 8) + ((x[15] << 24) + (x[14] << 16))));
                    s10 = (s32) (x + 16);
                    if ((x[8] + ((x[9] << 8) + ((x[11] << 24) + (x[10] << 16)))) == 0x100 && b1 == 16) {
                        s14 = 0x2000;
                    } else {
                        s14 = 0x200;
                    }
                    break;
                } else if (func_020d57d8(x, "CMNT", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                } else if (func_020d57d8(x, "EXTR", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                }
            }
        }
        if (w != 0 && func_020d57d8(w, "NCSC", 4) == 0) {
            d = ((w[15] << 8) + w[14]);
            x = w + ((w[13] << 8) + w[12]);
            for (k = 0; k < d; k++) {
                if (func_020d57d8(x, "SCRN", 4) == 0) {
                    s18 = (x[8] + ((x[9] << 8) + ((x[11] << 24) + (x[10] << 16))));
                    s1c = (x[12] + ((x[13] << 8) + ((x[15] << 24) + (x[14] << 16))));
                    s20 = (s32) (x + 24);
                    break;
                } else if (func_020d57d8(x, "CLRF", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                } else if (func_020d57d8(x, "CLRC", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                } else if (func_020d57d8(x, "LINK", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                } else if (func_020d57d8(x, "CMNT", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                } else if (func_020d57d8(x, "EXTR", 4) == 0) {
                    x += (x[4] + ((x[5] << 8) + ((x[7] << 24) + (x[6] << 16))));
                }
            }
        }
        mUnk_031c = s8;
        mUnk_0320 = s10;
        mUnk_0318 = s20;
        mUnk_0328 = s1;
        mUnk_032c = s14;
        mUnk_0324 = s18;
        mUnk_0326 = s1c;
        mUnk_0348 = 0;
        mUnk_034a = 0;
        mUnk_034c = 0;
        mUnk_0350 = 0;
    }
    Unk020519ccT *u;
    Unk020519ccS *g = mUnk_0350;
    if (g == 0 || g->mUnk_10 == 0) {
        mUnk_0360 = 0;
    } else {
        for (u = g->mUnk_10; u != 0; u++) {
            if (u >= g->mUnk_00) {
                mUnk_0360 = u - g->mUnk_10;
                break;
            }
        }
    }
    if (func_020569d0_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

#pragma thumb on

Unk020519ccM *MapData::func_020568dc(s32 a) {
    if (mUnk_0350 != 0 && a > 0) {
        return (Unk020519ccM *) (mUnk_0350->mUnk_10 + a);
    }
    return 0;
}

MapData::~MapData() {
    if (mUnk_034c != 0) {
        func_020b20b0((void *) mUnk_0318);
    }
    if (mUnk_0314 != 0) {
        ::operator delete(mUnk_0314);
    }
    func_020b20b0(mUnk_0310);
}
