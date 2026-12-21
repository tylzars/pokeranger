#include "main/code_0207b554.h"
#include "main/code_0208f8c8.h"
#include "main/code_0207932c.h"
#include "main/code_02078df0.h"
#include "main/code_020878ac.h"
#include "main/code_02029f5c.h"
#include "main/code_0208e140.h"
#include "main/code_02074ad4.h"
#include "main/code_0208fcd0.h"
#include "main/code_0207dae0.h"
#include "main/code_02029ee4.h"
#include "main/code_02065c30.h"
#include "main/code_020717f8.h"
#include "main/code_0202a140.h"
#include "main/code_020901d4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b45b8.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_020964f8.h"
#include "main/code_020965c8.h"
#include "main/code_020b6714.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "file_archive_access_7.h"
#include "code_020c5034.h"
#include "main/code_02079d88.h"
#include "main/code_0201dba4.h"
#include "main/code_0207208c.h"
#include "main/code_02097f74.h"
#include "main/code_020147d4.h"
#include "main/code_020b44a0.h"

#pragma thumb on

void UnkStruct_0207e554::func_0207b554() {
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

void UnkStruct_0207e554::func_0207b724(s32 a) {
    s32 i;
    s32 k;
    switch (a) {
        case 7:
            for (i = 1; i < 10; i++) {
                func_0202a148(mUnk_7100[i], data_020e8600[i]);
                func_0208e448((Unk0208fc40 *) ((u8 *) mUnk_7088[i + 1] + 4), mUnk_7100[i], 24, 8);
            }
            break;
        case 14:
            for (i = 1; i < 10; i++) {
                func_0202a148(mUnk_7100[i], data_020e8600[i]);
                func_0208e448((Unk0208fc40 *) ((u8 *) mUnk_7088[i + 1] + 4), mUnk_7100[i], 24, 8);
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
    const u8 *u;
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
        r = func_020b2118(12);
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
            func_020b45b8(&f, (u8 *) s);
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

void UnkStruct_0207e554::func_0207b7c0(s32 a, s32 b) {
    s32 i;
    Unk020ea5c4 *e;
    Unk020f4fd0 *g;
    u16 *w;
    u32 *q;
    u32 m;
    u16 h;
    if (b < 14) {
        i = b;
        if (func_0202a140((Unk020295fc *) ((u8 *) mUnk_7088[b] + 4)) == 6 ||
            func_0202a140((Unk020295fc *) ((u8 *) mUnk_7088[b] + 4)) == 7) {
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
        switch (func_0202a140((Unk020295fc *) ((u8 *) mUnk_7088[b] + 4))) {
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
        func_0208e448((Unk0208fc40 *) ((u8 *) mUnk_7088[b] + 4), mUnk_70c8[b], 0, 4);
        if (e->mUnk_0c[b] != 0xd40001) {
            func_02029f5c(mUnk_70c8[b], 0);
        } else {
            func_02029f5c(mUnk_70c8[b], 1);
        }
    }
}

void UnkStruct_0207e554::func_0207ba68(s32 a) {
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

void UnkStruct_0207e554::func_0207babc() {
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

void UnkStruct_0207e554::func_0207bb48() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (i < 0) {
                func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), -82,
                              func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[i] + 4)), (u8) (i << 2), 18);
            } else if (i == 0) {
                func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), 0x102,
                              func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[i] + 4)), 0, 18);
            } else {
                func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), 0x102,
                              func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[i] + 4)), (u8) ((5 - i) << 2), 18);
            }
        }
    }
    mUnk_8180 = 15;
}

void UnkStruct_0207e554::func_0207bc10() {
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
                y = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[i] + 4));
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
                y = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[i] + 4));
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

void UnkStruct_0207e554::func_0207bd4c() {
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

void UnkStruct_0207e554::func_0207be3c() {
    Unk020ea5c4 *e;
    s32 i;
    u8 d;
    s32 y;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        for (i = 0; i < e->mUnk_04; i++) {
            if (i < 1) {
                y = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[i] + 4));
                func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), (u16) func_02029ef4((u8 *) mUnk_7088[i] + 4),
                              (u16) y, 0, 18);
            } else {
                d = 0;
                if (mUnk_8198 > 0 && i == 2 && mUnk_8188 != 1 && mUnk_8188 != 11) {
                    d = 20;
                }
                if (mUnk_8198 == 0) {
                    func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else if (mUnk_8198 == 1 && (mUnk_8188 == 1 || mUnk_8188 == 11)) {
                    func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else if (i == 1) {
                    func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), e->mUnk_08[1].mUnk_00,
                                  e->mUnk_08[1].mUnk_02, d, 18);
                } else {
                    s32 r = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[2] + 4));
                    s32 t = func_02029ef4((u8 *) mUnk_7088[2] + 4);
                    func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), t, r, d, 18);
                }
            }
        }
    }
    mUnk_8180 = 12;
}

void UnkStruct_0207e554::func_0207bf94() {
    if (mUnk_7088[4]->mUnk_80 == 0 && mUnk_7088[4]->mUnk_7f == 0) {
        mUnk_8188 = mUnk_818c;
        mUnk_8180 = 4;
        func_0207ba68(mUnk_8188);
        func_0207b038();
        func_0207b724(mUnk_8188);
    }
}

void UnkStruct_0207e554::func_0207bfe8() {
    if (mUnk_818c == 1) {
        func_0208e2fc(mUnk_7088[4], 0x102, 106);
        func_0208e350(mUnk_7088[4], 4);
        func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[4] + 4), 1, 0, 0, 64, 28);
        func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[4], 4), 176, 106, 0, 18);
        func_0208e334(mUnk_7088[4], 0);
        func_0207ba68(mUnk_818c);
        func_0207b724(mUnk_818c);
    } else {
        func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[4], 4), 0x102, 106, 0, 18);
    }
    mUnk_8180 = 10;
}

void UnkStruct_0207e554::func_0207c088() {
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
void UnkStruct_0207e554::func_0207c108() {
    Unk020ea5c4 *e;
    s32 i;
    e = &data_020ea5c4[mUnk_818c];
    if (e != 0) {
        for (i = 0; i < 16; i++) {
            func_0208e2c4(mUnk_7088[i], 1);
            if (i >= e->mUnk_04) {
                func_0208e458(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4));
                func_0208e2fc(mUnk_7088[i], 0, 200);
                func_0208e334(mUnk_7088[i], 1);
            } else if (i == 0) {
                func_0208e350(mUnk_7088[i], 1);
                func_0208e2fc(mUnk_7088[i], e->mUnk_08[i].mUnk_00, e->mUnk_08[i].mUnk_02);
            } else {
                if (i == 1 && mUnk_818c != 1 && mUnk_818c != 11) {
                    if (mUnk_8188 == 2 || mUnk_818c == 4) {
                        func_0208e350(mUnk_7088[i], 6);
                        func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 74, 28);
                    } else {
                        func_0208e350(mUnk_7088[i], 3);
                        func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                    }
                    mUnk_7088[i]->mUnk_84->mUnk_50 = 0;
                    mUnk_7088[i]->mUnk_84->mUnk_52 = 0;
                } else if (i == 4 && (mUnk_818c == 1 || mUnk_818c == 11)) {
                    func_0208e350(mUnk_7088[i], 0);
                    func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                    mUnk_7088[i]->mUnk_84->mUnk_50 = 2;
                    mUnk_7088[i]->mUnk_84->mUnk_52 = 2;
                } else {
                    if (mUnk_818c == 2) {
                        func_0208e350(mUnk_7088[i], 7);
                        func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 74, 28);
                    } else {
                        func_0208e350(mUnk_7088[i], 4);
                        func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[i] + 4), 1, 0, 0, 64, 28);
                    }
                    mUnk_7088[i]->mUnk_84->mUnk_50 = 2;
                    mUnk_7088[i]->mUnk_84->mUnk_52 = 2;
                }
                func_0208e2fc(mUnk_7088[i], e->mUnk_08[1].mUnk_00, e->mUnk_08[1].mUnk_02);
                func_0208e468(OFFSET_PTR(Unk0208fc40, mUnk_7088[i], 4), e->mUnk_08[i].mUnk_00, e->mUnk_08[i].mUnk_02, 0,
                              18);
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

void UnkStruct_0207e554::func_0207c338() {
    Unk020ea5c4 *e;
    s32 i;
    s16 a;
    s16 b;
    s16 x;
    s16 y;
    e = &data_020ea5c4[mUnk_8188];
    if (e != 0) {
        a = func_02029ef4((u8 *) mUnk_7088[1] + 4);
        b = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[1] + 4));
        for (i = 2; i < e->mUnk_04; i++) {
            x = func_02029ef4((u8 *) mUnk_7088[i] + 4);
            y = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[i] + 4));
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

void UnkStruct_0207e554::func_0207c418() {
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

void UnkStruct_0207e554::func_0207c450() {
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
                func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 64, 28);
            } else {
                x = func_02029ef4((u8 *) mUnk_7088[n] + 4);
                y = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[mUnk_8198] + 4));
                a = func_02029ef4((u8 *) mUnk_7088[1] + 4);
                b = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[1] + 4));
                c = func_0202a140(mUnk_7088[mUnk_8198]->mUnk_70);
                d = func_0202a140(mUnk_7088[1]->mUnk_70);
                func_0208e2fc(mUnk_7088[mUnk_8198], (s16) a, (s16) b);
                func_0202a148(mUnk_7088[mUnk_8198]->mUnk_70, d);
                func_0208e2fc(mUnk_7088[1], (s16) x, (s16) y);
                func_0208e350(mUnk_7088[1], 3);
                func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[1] + 4), 1, 0, 0, 64, 28);
                func_0202a148(mUnk_7088[1]->mUnk_70, c);
                n = 1;
            }
        } else if (n == 1) {
            return;
        } else if (n == 2) {
            if (mUnk_8188 == 2) {
                func_0208e350(mUnk_7088[n], 6);
                func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 74, 28);
            } else {
                func_0208e350(mUnk_7088[n], 3);
                func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[mUnk_8198] + 4), 1, 0, 0, 64, 28);
            }
        } else {
            x = func_02029ef4((u8 *) mUnk_7088[n] + 4);
            y = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[mUnk_8198] + 4));
            a = func_02029ef4((u8 *) mUnk_7088[2] + 4);
            b = func_02029eec((Unk020295fc *) ((u8 *) mUnk_7088[2] + 4));
            c = func_0202a140(mUnk_7088[mUnk_8198]->mUnk_70);
            d = func_0202a140(mUnk_7088[2]->mUnk_70);
            func_0208e2fc(mUnk_7088[mUnk_8198], (s16) a, (s16) b);
            func_0202a148(mUnk_7088[mUnk_8198]->mUnk_70, d);
            func_0208e2fc(mUnk_7088[2], (s16) x, (s16) y);
            if (mUnk_8188 == 2) {
                func_0208e350(mUnk_7088[2], 6);
                func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[2] + 4), 1, 0, 0, 74, 28);
            } else {
                func_0208e350(mUnk_7088[2], 3);
                func_0208fdb4((Unk0208fc40 *) ((u8 *) mUnk_7088[2] + 4), 1, 0, 0, 64, 28);
            }
            func_0202a148(mUnk_7088[2]->mUnk_70, c);
            n = 2;
        }
    }
    func_0208e1d4(mUnk_7088[n], 2, 2, 10, 5);
    func_0208e2c4(mUnk_7088[n], 0);
}

void UnkStruct_0207e554::func_0207c718() {
    if (mUnk_8198 == 0) {
        func_0207abcc(11, 15, 3, 0, 0);
    }
}
