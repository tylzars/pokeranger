#include "main/code_02074ad4.h"
#include "main/code_0208e140.h"
#include "main/code_0208fcd0.h"
#include "main/code_0202c2e0.h"
#include "main/code_02001af4.h"

int UnkStruct_02074ad4::func_02074ad4(int a, int b) {
    if (func_02001af4(data_020f1878->mUnk_1c) & 0x4000) {
        if (func_0208fd3c(mUnk_a2c8, a, b)) {
            return 1;
        }
    } else {
        if (func_02001af4(data_020f1878->mUnk_1c) & 2) {
            return 1;
        }
        if (func_02001af4(data_020f1878->mUnk_1c) & 8) {
            mUnk_36 = 1;
            return 1;
        }
    }
    return 0;
}

int UnkStruct_02074ad4::func_02074b44() {
    if (func_02020278(this)) {
        if (func_0202025c(this)) {
            return 1;
        }
    }
    return 0;
}

void UnkStruct_02074ad4::func_02074b64() {
    func_0208cca4(this, 1, 0, 10, 0);
    mUnk_a312 = 4;
}

// non-matching: order: the two vtable calls on the object at +4 load the vtable word with ldr r2, [r4, #4] instead of
// ldr r2, [r0, #0] (4 words)
int UnkStruct_02074ad4::func_02074b84() {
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
    UnkStruct_02074ad4B *p;

    func_0208e6f4(&mUnk_87a0);
    func_0208a04c(this);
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
            a = data_020f1878->mUnk_1e;
            b = data_020f1878->mUnk_20;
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
                        p = &mUnk_04;
                        ((void (*)(UnkStruct_02074ad4B *, int)) p->mUnk_00[2])(p, 0x25);
                    }
                }
            }
            if (func_02074ad4(a, b)) {
                p = &mUnk_04;
                ((void (*)(UnkStruct_02074ad4B *, int)) p->mUnk_00[2])(p, 0x20);
                func_0208df44(mUnk_a2c8, 0, 1, 1, 0, 0);
                mUnk_87a0.mUnk_0e4c = 4;
                mUnk_87a0.mUnk_0e50 = 8;
                mUnk_87a0.mUnk_0e52 = 0;
                mUnk_a312 = 3;
            }
            break;
        case 3:
            if (mUnk_a2c8->mUnk_64 == 0) {
                vfunc_4();
            }
            break;
        case 4:
            if (vfunc_5()) {
                mUnk_1c = 24;
                mUnk_1e = -32;
                return 3;
            }
            break;
    }
    func_02073e3c(this);
    return 27;
}

UnkStruct_02074ad4::~UnkStruct_02074ad4() {
    s32 i;
    void *p;

    p = mUnk_a2c8;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            func_020b20cc(p);
        }
    }
    for (i = 0; i < 4; i++) {
        p = mUnk_a2cc[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                func_020b20cc(p);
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
    func_0208da60(&mUnk_a2dc);
    func_0208fbf8(&mUnk_95f8);
    func_0202a2b8(&mUnk_87a0.mUnk_0e00);
    func_0202c23c(&mUnk_8778);
    func_0202c23c(&mUnk_8750);
    func_02096640(&mUnk_6f24);
}

// non-matching: regs: the halfword stores of 24 and 19 use r1, not r2 (3 words)
UnkStruct_02074ad4::UnkStruct_02074ad4() {
    UnkStruct_02074ad4C *c;
    UnkStruct_02074ad4D *d;

    func_02096654(&mUnk_6f24);
    mUnk_8748 = 0;
    mUnk_874c = 0;
    func_0202c2e0(&mUnk_8750, 0);
    func_0202c2e0(&mUnk_8778, 0);
    c = &mUnk_87a0;
    func_0202a830(&c->mUnk_0e00, 0x20);
    c->mUnk_0e4c = 0;
    c->mUnk_0e50 = 0;
    c->mUnk_0e52 = 0;
    c->mUnk_0e54 = 24;
    c->mUnk_0e56 = 19;
    d = &mUnk_95f8;
    func_0208fffc(&d->mUnk_0c24);
    d->mUnk_0c90 = 0;
    d->mUnk_0c94 = 0;
    d->mUnk_0c98 = 0;
    d->mUnk_0c9c = 0;
    d->mUnk_0ca0 = 0;
    d->mUnk_0ca4 = 0;
    d->mUnk_0ca8 = 0;
    d->mUnk_0caa = 0;
    d->mUnk_0cac = 0;
    d->mUnk_0cb0 = 0;
    d->mUnk_0cb4 = 0;
    d->mUnk_0cb8 = 0;
    d->mUnk_0cba = 0;
    d->mUnk_0cbc = 0;
    d->mUnk_0cbe = 0;
    d->mUnk_0cc0 = 0;
    d->mUnk_0cc1 = 0;
    d->mUnk_0cc4 = 0;
    mUnk_a2c0 = 0;
    mUnk_a2c4 = 0;
    mUnk_a2c8 = 0;
    func_0208daa8(&mUnk_a2dc, 3);
    mUnk_a310 = 0;
    mUnk_a312 = 0;
    mUnk_a313 = 0;
    mUnk_a314 = 0;
    mUnk_a315 = 0;
    func_0201d5e0(*this, 2);
    func_0208a028(this);
    func_020899f4(this);
    func_0208e818(&mUnk_87a0, data_020eaa10[22]);
    func_02029f10(&mUnk_87a0.mUnk_0e00, 24, -32);
    func_02029f5c(&mUnk_87a0.mUnk_0e00, 0);
    mUnk_87a0.mUnk_0e4c = 3;
    mUnk_87a0.mUnk_0e50 = 8;
    mUnk_87a0.mUnk_0e52 = 0;
}

void UnkStruct_02074ad4::func_020753f0() {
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

void UnkStruct_02074ad4::func_0207548c() {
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

void UnkStruct_02074ad4::func_02075528() {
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
