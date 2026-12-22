#include "main/code_02073eb8.h"
#include "main/code_0208d6bc.h"
#include "main/code_02089a2c.h"
#include "main/code_020899f4.h"
#include "main/code_0208e140.h"
#include "main/code_0208fcd0.h"
#include "main/code_0202c2e0.h"
#include "main/code_02001af4.h"
#include "main/code_0201d5c4.h"
#include "main/code_02072d54.h"
#include "main/code_02029ee4.h"
#include "main/code_0208cca4.h"
#include "main/code_0201a104.h"
#include "main/code_0201a2ec.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201a654.h"
#include "main/code_02019218.h"
#include "main/code_020878ac.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_02096594.h"
#include "main/code_02096568.h"
#include "main/code_020b46d8.h"
#include "code_020c5034.h"
#include "main/code_020b6714.h"
#include "main/code_0207dae0.h"
#include "main/code_020717f8.h"
#include "main/code_0208e074.h"
#include "main/code_0208e114.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_020c4000.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_0207208c.h"
#include "main/code_02097f74.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

int MenuClearChecker::func_02074ad4(int a, int b) {
    if (func_02001af4(&data_020f1878->mUnk_1c) & 0x4000) {
        if (func_0208fd3c(mUnk_a2c8, a, b)) {
            return 1;
        }
    } else {
        if (func_02001af4(&data_020f1878->mUnk_1c) & 2) {
            return 1;
        }
        if (func_02001af4(&data_020f1878->mUnk_1c) & 8) {
            mUnk_36 = 1;
            return 1;
        }
    }
    return 0;
}

int MenuClearChecker::func_02074b44() {
    if (func_02020278(this)) {
        if (func_0202025c(this)) {
            return 1;
        }
    }
    return 0;
}

void MenuClearChecker::func_02074b64() {
    func_0208cca4(this, 1, 0, 10, 0);
    mUnk_a312 = 4;
}

int MenuClearChecker::func_02074b84() {
    s32 a;
    s32 b;
    s32 v1;
    s32 e;
    s32 v2;
    s32 f1;
    s32 t1;
    s32 u1;
    s32 h1;
    s32 f2;
    s32 h2;
    s32 f3;
    s32 t3;
    s32 u3;
    s32 h3;
    s32 f4;
    s32 h4;
    s32 i;
    s32 r;
    s32 t2;
    s32 t4;
    u8 c;
    u8 d;

    func_0208e6f4(&mUnk_87a0);
    func_0208a04c((MenuPlayerSub *) this);
    switch (mUnk_a312) {
        case 0:
            func_020745ec(this);
            func_020746f8(this);
            mUnk_a312 = 2;
            func_0208cc78(this, 10);
            break;
        case 2:
            if (func_02020278(this) == 0) {
                break;
            }
            a = data_020f1878->mUnk_1c.mUnk_02;
            b = data_020f1878->mUnk_1c.mUnk_04;
            func_0208dc20(&mUnk_a2dc, a, b);
            if (mUnk_a315 == 1) {
                for (i = 0; i < 4; i++) {
                    if (mUnk_a2cc[i]->mUnk_7c != 0) {
                        break;
                    }
                    if (mUnk_a2cc[i]->mUnk_7b != 0) {
                        break;
                    }
                }
                if (i == 4) {
                    mUnk_a315 = 0;
                }
            }
            if (mUnk_a315 == 0) {
                c = mUnk_a2dc.mUnk_15;
                d = mUnk_a314;
                if (c != d) {
                    e = d + 3;
                    r = e % 4;
                    if (d < c) {
                        if (c - d > 1) {
                            mUnk_a314 = c - 1;
                            f1 = 0;
                            h1 = 0;
                            for (i = 0; i < 4; i++) {
                                v1 = mUnk_a314 + i;
                                func_02073eb8(this, v1 % 4, (signed char) v1);
                                func_0208e020(mUnk_a2cc[(mUnk_a314 + i) % 4], f1);
                                t1 = func_02029ef4(mUnk_a2cc[0]);
                                func_0208e140(mUnk_a2cc[(mUnk_a314 + i) % 4], t1, i * 48 + 64);
                                u1 = func_02029ef4(mUnk_a2cc[i]);
                                func_0208e468(mUnk_a2cc[(mUnk_a314 + i) % 4], u1, (i - 1) * 48 + 64, h1, 16);
                            }
                        } else {
                            func_02073eb8(this, r, (signed char) e);
                            t2 = func_02029ef4(mUnk_a2cc[0]);
                            func_0208e140(mUnk_a2cc[r], (s16) t2, 0xd0);
                            f2 = 0;
                            h2 = 0;
                            for (i = 0; i < 4; i++) {
                                t2 = func_02029ef4(mUnk_a2cc[i]);
                                func_0208e468(mUnk_a2cc[(mUnk_a314 + i) % 4], t2, (i - 1) * 48 + 64, f2, 16);
                                func_0208e020(mUnk_a2cc[(mUnk_a314 + i) % 4], h2);
                            }
                        }
                        func_02073e00(this, 2);
                        mUnk_a314 = mUnk_a314 + 1;
                    } else {
                        if (d - c > 1) {
                            mUnk_a314 = c;
                            f3 = 0;
                            h3 = 0;
                            for (i = 0; i < 4; i++) {
                                v2 = mUnk_a314 + i;
                                func_02073eb8(this, v2 % 4, (signed char) v2);
                                func_0208e020(mUnk_a2cc[(mUnk_a314 + i) % 4], f3);
                                t3 = func_02029ef4(mUnk_a2cc[0]);
                                func_0208e140(mUnk_a2cc[(mUnk_a314 + i) % 4], t3, (i - 1) * 48 + 64);
                                u3 = func_02029ef4(mUnk_a2cc[i]);
                                func_0208e468(mUnk_a2cc[(mUnk_a314 + i) % 4], u3, i * 48 + 64, h3, 16);
                            }
                        } else {
                            func_02073eb8(this, r, (signed char) (d - 1));
                            t4 = func_02029ef4(mUnk_a2cc[0]);
                            func_0208e140(mUnk_a2cc[r], (s16) t4, 16);
                            f4 = 0;
                            h4 = 0;
                            for (i = 0; i < 4; i++) {
                                t4 = func_02029ef4(mUnk_a2cc[i]);
                                func_0208e468(mUnk_a2cc[(mUnk_a314 + i) % 4], t4, ((i + 1) % 4) * 48 + 64, f4, 16);
                                func_0208e020(mUnk_a2cc[(mUnk_a314 + i) % 4], h4);
                            }
                            mUnk_a314 = mUnk_a314 - 1;
                        }
                        func_02073e00(this, 1);
                    }
                    mUnk_a315 = 1;
                    if (mUnk_a2dc.mUnk_18 != 0) {
                        this->UnkStruct_0208a3b0::mUnk_04.vfunc_2(0x25);
                    }
                }
            }
            if (func_02074ad4(a, b)) {
                this->UnkStruct_0208a3b0::mUnk_04.vfunc_2(0x20);
                func_0208df44(mUnk_a2c8, 0, 1, 1, 0, 0);
                mUnk_87a0.mUnk_0e4c = 4;
                mUnk_87a0.mUnk_0e50 = 8;
                mUnk_87a0.mUnk_0e52 = 0;
                mUnk_a312 = 3;
            }
            break;
        case 3:
            if (mUnk_a2c8->mUnk_64 == 0) {
                vfunc_3();
            }
            break;
        case 4:
            if (vfunc_4()) {
                mUnk_1c = 24;
                mUnk_1e = -32;
                return 3;
            }
            break;
    }
    func_02073e3c(this);
    return 27;
}

MenuClearChecker::~MenuClearChecker() {
    s32 i;
    CursorObjBase *p;

    p = mUnk_a2c8;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
    }
    for (i = 0; i < 4; i++) {
        p = mUnk_a2cc[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
        }
    }
    if (mUnk_a2c4 != 0) {
        func_020b20b0(mUnk_a2c4);
    }
    if (mUnk_a2c0 != 0) {
        func_020b20b0(mUnk_a2c0);
    }
    if (mUnk_8748 != 0) {
        func_020b20b0(mUnk_8748);
    }
    if (mUnk_874c != 0) {
        func_020b20b0(mUnk_874c);
    }
    func_0201d5a8(*this);
    func_020b6714(data_020f5008, 0x56, 1);
}

MenuClearChecker::MenuClearChecker(s32 *a)
    : mUnk_8748(0), mUnk_874c(0), mUnk_8750(0), mUnk_8778(0), mUnk_a2c0(0), mUnk_a2c4(0), mUnk_a2c8(0), mUnk_a2dc(3) {
    mUnk_a310 = 0;
    mUnk_a312 = 0;
    mUnk_a313 = 0;
    mUnk_a314 = 0;
    mUnk_a315 = 0;
    func_0201d5e0(*this, 2);
    func_0208a028((MenuPlayerSub *) this);
    func_020899f4((MenuPlayerSub *) this);
    func_0208e818(&mUnk_87a0, data_020eaa10[22]);
    func_02029f10(&mUnk_87a0.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_87a0.mUnk_0e00, 0);
    mUnk_87a0.mUnk_0e4c = 3;
    mUnk_87a0.mUnk_0e50 = 8;
    mUnk_87a0.mUnk_0e52 = 0;
}

void MenuClearChecker::func_020753f0() {
    u32 v;
    s32 i;
    s32 f;

    v = ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_27(0);
    if (v >= 0x270f) {
        v = 0x270f;
    }
    if (mUnk_1498 != v) {
        mUnk_1498 = v;
        f = 1;
        for (i = 0; i < 4; i++) {
            if (f) {
                func_02029f5c(mUnk_1480[3 - i], 0);
                func_0202a148(mUnk_1480[3 - i], v % 10);
                v = v / 10;
                if (v == 0) {
                    f = 0;
                }
            } else {
                func_02029f5c(mUnk_1480[3 - i], 1);
            }
        }
    }
}

void MenuClearChecker::func_0207548c() {
    u32 v;
    s32 i;
    s32 f;

    v = ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_25(0);
    if (v >= 0x98967f) {
        v = 0x98967f;
    }
    if (mUnk_1494 != v) {
        mUnk_1494 = v;
        f = 1;
        for (i = 0; i < 7; i++) {
            if (f) {
                func_02029f5c(mUnk_1464[6 - i], 0);
                func_0202a148(mUnk_1464[6 - i], v % 10 + 10);
                v = v / 10;
                if (v == 0) {
                    f = 0;
                }
            } else {
                func_02029f5c(mUnk_1464[6 - i], 1);
            }
        }
    }
}

void MenuClearChecker::func_02075528() {
    u32 v;
    u32 a;
    u32 h;
    u32 m;
    u32 s;
    s32 i;

    a = mUnk_149c;
    if (a != 0) {
        if ((s32) a < 20) {
            ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_29(0, a);
            mUnk_149c = 0;
        } else {
            ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_29(0, 20);
            mUnk_149c = mUnk_149c - 20;
        }
    }
    v = ((UnkStruct_020f18c8B *) data_020f18c8)->vfunc_28(0);
    if (v >= 0x8ca0) {
        v = 0x8c9f;
    }
    if (mUnk_1490 == v) {
        return;
    }
    if (mUnk_1490 > 0x258 && v <= 0x258) {
        for (i = 0; i < 5; i++) {
            mUnk_1444[i]->mUnk_2d = 1;
        }
        for (i = 0; i < 3; i++) {
            mUnk_1458[i]->mUnk_2d = 1;
        }
    } else if (mUnk_1490 <= 0x258 && v > 0x258) {
        for (i = 0; i < 5; i++) {
            mUnk_1444[i]->mUnk_2d = 0;
        }
        for (i = 0; i < 3; i++) {
            mUnk_1458[i]->mUnk_2d = 0;
        }
    }
    mUnk_1490 = v;
    if (v < 0x8c9f) {
        h = v / 3600;
        m = (v - h * 3600) / 60;
        s = (v % 60) * 100 / 60;
    } else {
        h = 9;
        m = 59;
        s = 99;
    }
    func_0202a148(mUnk_1444[0], h + 20);
    func_0202a148(mUnk_1444[1], m / 10 + 20);
    func_0202a148(mUnk_1444[2], m % 10 + 20);
    func_0202a148(mUnk_1444[3], s / 10 + 20);
    func_0202a148(mUnk_1444[4], s % 10 + 20);
}

#pragma thumb on

static inline s32 func_02073eb8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_02073eb8_inline2() {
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
            if (func_02073eb8_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

static inline u32 func_02073eb8_inline3(u32 x) {
    x = x * 0x980;
    return x;
}

static inline u32 func_02073eb8_inline4(u32 n) {
    return (u32) n;
}

void func_02073eb8(MenuClearChecker *a, int b, signed char c) {
    u32 v;
    u32 t;
    u32 m;
    u32 n;
    u32 n2;
    if (c == 9) {
        if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
            data_020f474c->mUnk_08 = 180;
        } else {
            data_020f474c->mUnk_08 = 179;
        }
    }
    v = 0;
    t = data_020ea6e0[c].mUnk_00;
    if (t != 0) {
        u32 k = t & 0x0f000000;
        switch (k) {
            case 0x01000000:
                v = func_0201a62c(data_020f18b0, t);
                break;

            case 0x02000000:
                v = func_0201a2ec(data_020f18b0, t);
                break;
        }

    } else {
        switch (c) {
            case 0:
                v = func_0201a7b0(func_0201a180(data_020f18b0, 0x14000000)) +
                    func_0201a788(func_0201a180(data_020f18b0, 0x14000002));
                break;

            case 6:
                v = func_0201a764(func_0201a180(data_020f18b0, 0x14000003)) * 33 / 10 / 100;
                break;

            case 9:
                if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
                    v = func_0201a5c8(data_020f18b0, 0x21000000, 18);
                } else {
                    v = func_0201a5c8(data_020f18b0, 0x21000000, 17);
                }
                break;

            case 12:
                v = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_9d4;
                break;
        }
    }
    m = data_020ea6dc[c].mUnk_00;
    if (v > m) {
        v = m;
    }
    data_020f474c->mUnk_18 = v;
    n = func_02073eb8_inline3(b);
    n = func_02073eb8_inline4(n);
    func_02096610(&a->mUnk_6f24, 24, 2, (u32 *) ((u8 *) (&a->mUnk_4924) + (n & ~3)));
    func_02096468(&a->mUnk_6f24, func_02073eb8_inline2()->mUnk_00);
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 19, data_020ea6d4[c].mUnk_00));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  n + a->mUnk_a2cc[0]->mUnk_20->mUnk_00->mUnk_00, a->mUnk_6f24.mUnk_08);
    b = b * 0x4c + 0x30;
    n2 = b;
    n2 <<= 5;
    func_02096610(&a->mUnk_6f24, 14, 2, (u32 *) ((u8 *) (&a->mUnk_4924) + (n2 & ~3)));
    func_02096468(&a->mUnk_6f24, func_02073eb8_inline2()->mUnk_00);
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_02096524(&a->mUnk_6f24);
    func_02096568(&a->mUnk_6f24, func_02097f74(data_020f474c, 19, data_020ea6d8[c].mUnk_00));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  n2 + a->mUnk_a2cc[0]->mUnk_20->mUnk_00->mUnk_00, a->mUnk_6f24.mUnk_08);
}

void func_02074308(MenuClearChecker *a) {
    Unk020f4fd0 *g;
    func_02096610(&a->mUnk_6f24, 4, 2, &a->mUnk_4824);
    g = func_02073eb8_inline2();
    func_02096468(&a->mUnk_6f24, g->mUnk_00);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_02096608(&a->mUnk_6f24, 1, 2, 0);
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_020965e8(&a->mUnk_6f24, 0, 2);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 22, 0xd40013));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    func_020b6618(data_020f5008, 150, (s32) GX_LoadOBJ, (s32) a->mUnk_6f24.mUnk_04,
                  a->mUnk_a2c8->mUnk_20->mUnk_00->mUnk_00 + 0x480, a->mUnk_6f24.mUnk_08);
}

void func_02074480(MenuClearChecker *a) {
    Unk020f4fd0 *g;
    u32 *p;
    func_02096610(&a->mUnk_6f24, 12, 2, &a->mUnk_4524);
    g = func_02073eb8_inline2();
    func_02096468(&a->mUnk_6f24, g->mUnk_00);
    a->mUnk_6f24.mUnk_00 &= ~2;
    func_02096608(&a->mUnk_6f24, 1, 14, 13);
    func_020965f8(&a->mUnk_6f24, 0, 0);
    func_020965e8(&a->mUnk_6f24, 0, 2);
    func_02096524(&a->mUnk_6f24);
    func_02096594(&a->mUnk_6f24, func_02097f74(data_020f474c, 22, 0xd40012));
    DC_FlushRange(a->mUnk_6f24.mUnk_04, a->mUnk_6f24.mUnk_08);
    p = a->mUnk_6f24.mUnk_04;
    func_020c4b5c(p, func_0201cf50((Unk0201cf50 *) func_0202b680((Unk0202b680 *) &a->mUnk_8750)) + 0xb20,
                  a->mUnk_6f24.mUnk_08);
}

static inline u32 func_020745ec_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_020745ec(MenuClearChecker *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, "menubg/menu_record1_R.dat");
    if (a->mUnk_8748 == 0) {
        a->mUnk_8748 = func_020b20e8(func_020745ec_inline(&f, 1));
    }
    func_020b44a0(&f, a->mUnk_8748, 0);
    DC_FlushRange(a->mUnk_8748, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_8748, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    b->mUnk_04->mUnk_04 = 0xb20;
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_8750, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_8750, &a->mUnk_6f48);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_8750, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_8750, b, 1, 0, 0);
    func_020b6714(data_020f5008, 86, 0);
    func_02074480(a);
    func_0201d5c4(&(BgHandle &) *a);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020746f8(MenuClearChecker *a) {
    Unk020b4f84 u;
    FSFile f;
    u8 *t;
    CursorObjBase *p;
    CursorObjBase *q;
    s32 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_a2c0 == 0) {
        func_020b45b8(&f, "menu/icon_record2.dat");
        a->mUnk_a2c0 = func_020b20e8(func_020745ec_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_a2c0, 0);
        DC_FlushRange(a->mUnk_a2c0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_a2c0, func_020b4554(&f));
        t = func_020b4f84(&u, 0);
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_a2c8 = p;
        func_0208e074(a->mUnk_a2c8, (s32) t, 0, 1, 2, 1, 1);
        func_0208e140(a->mUnk_a2c8, 204, 24);
        func_0208e160(a->mUnk_a2c8, 0);
        func_0208fdb4(a->mUnk_a2c8, 1, -32, -12, 32, 8);
        a->mUnk_a2c8->mUnk_69 = 1;
    }
    if (a->mUnk_a2c4 == 0) {
        func_020b45b8(&f, "menu/icon_record1.dat");
        a->mUnk_a2c4 = func_020b20e8(func_020745ec_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_a2c4, 0);
        DC_FlushRange(a->mUnk_a2c4, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_a2c4, func_020b4554(&f));
        t = func_020b4f84(&u, 0);
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_a2cc[0] = p;
        func_0208e074(a->mUnk_a2cc[0], (s32) t, 0, 0, 2, 1, 0);
        func_0208e140(a->mUnk_a2cc[0], 112, 64);
        func_0208e160(a->mUnk_a2cc[0], 0);
        func_0208e114(a->mUnk_a2cc[0], 1, 1);
        func_02073eb8(a, 0, 0);
        for (i = 1; i < 4; i++) {
            q = (CursorObjBase *) ::operator new(0xa4);
            if (q != 0) {
                func_0208e5cc(q, a->mUnk_a2cc[0]);
                q->mUnk_80 = 0;
            }
            a->mUnk_a2cc[i] = q;
            func_0208e140(a->mUnk_a2cc[i], 112, i * 48 + 64);
            func_0208e160(a->mUnk_a2cc[i], i);
            func_02073eb8(a, i, i);
        }
    }
    func_02074308(a);
    a->mUnk_a2dc.func_v0();
    func_0208dc04(&a->mUnk_a2dc, 16, 0);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void MenuClearChecker::vfunc_3() {
    func_020b66c8(data_020f5008, 97, 0, 0);
    func_020b6674(data_020f5008, 39, 1, 5, 1);
    func_020b6618(data_020f5008, 76, 2, 0, 1, 4);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1b00;
}

void MenuClearChecker::vfunc_2() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    func_020b5124(&u);
    func_020cbe2c(&f);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    func_020b6674(data_020f5008, 39, 1, 3, 1);
    func_020b6618(data_020f5008, 74, 1, 0, 1, 4);
    func_020b45b8(&f, "menubg/menu_record2_R.dat");
    if (mUnk_874c == 0) {
        mUnk_874c = func_020b20e8(func_020745ec_inline(&f, 1));
    }
    func_020b44a0(&f, mUnk_874c, 0);
    DC_FlushRange(mUnk_874c, func_020b4554(&f));
    func_020b5148(&u, mUnk_874c, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_8778, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_8778, &mUnk_6f48[0x800]);
    func_0202b5c8((Unk0202ba08 *) &mUnk_8778, 2, 0x2c00, 0x20, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_8778, b, 2, 0, 0);
    func_020b66c8(data_020f5008, 97, 0, 0);
    if (func_02073eb8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

#pragma thumb off
