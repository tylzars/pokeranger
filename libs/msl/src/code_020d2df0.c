#include "code_020d2df0.h"
#include "mbstring.h"
#include "code_020d2d28.h"
#include "code_020d2b04.h"
#include "wide_char_search.h"
#include "code_020d339c.h"
#include "code_020c6d70.h"
#include "code_020c615c.h"
#include "code_020c6258.h"

static char data_020f12d8[] = "%T";
static char data_020f12dc[] = "AM|PM";
static Unk020f12e4 data_020f12e4 = {func_020d339c, wctomb};
static char data_020f12ec[] = "%m/%d/%y";
static char data_020f1304[] = "%I:%M:%S %p";
static char data_020f1310[] = "%a %b %e %T %Y";
static char data_020f1350[] = "Sun|Sunday|Mon|Monday|Tue|Tuesday|Wed|Wednesday|Thu|Thursday|Fri|Friday|Sat|Saturday";
static u16 data_020f13a8[58] = {
    2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 0,  0,  0,
    0, 0, 0, 1, 3,  5,  7,  9,  11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51,
};
static char data_020f141c[] =
    "Jan|January|Feb|February|Mar|March|Apr|April|May|May|Jun|June|Jul|July|Aug|August|Sep|September|Oct|October|"
    "Nov|November|Dec|December";
static Unk020f1330 data_020f1330 = {
    data_020f12dc, data_020f1310, data_020f1304, data_020f12ec, data_020f12d8, data_020f1350, data_020f141c, "",
};
static Unk020f1320 data_020f1320 = {'A', 58, 0, data_020f13a8};
static Unk020f12f8 data_020f12f8 = {&data_020f1330, &data_020f1320, &data_020f12e4};
u8 *func_020d5948(u8 *a, const u8 *b, u32 c);

u32 func_020d3364(u8 *a, u16 b) {
    return data_020f12f8.mUnk_08->mUnk_04((char *) a, b);
}

u32 func_020d32d8(u8 *a, const u16 *b, u32 c) {
    u32 r;
    u32 n;
    u8 t[4];
    u8 *q;

    r = 0;
    if (a == 0 || b == 0) {
        return 0;
    }
    q = t;
    while (1) {
        if (*b == 0) {
            a[r] = 0;
            break;
        }
        n = func_020d3364(q, *b++);
        if (r + n > c) {
            break;
        }
        func_020d5948(a + r, q, n);
        r += n;
        if (r > c) {
            break;
        }
    }
    return r;
}

s32 func_020d31f0(FILE *a) {
    if (a == 0) {
        return func_020d2cb0();
    }
    if (a->mFailed != 0 || a->mKind == 0) {
        return -1;
    }
    if (a->mWriteMode == 1) {
        return 0;
    }
    if (a->mWriteState >= 3) {
        a->mWriteState = 2;
    }
    if (a->mWriteState == 2) {
        a->mBufferRemaining = 0;
    }
    if (a->mWriteState != 1) {
        a->mWriteState = 0;
        return 0;
    }
    if (func_020d2d28(a, 0) != 0) {
        a->mFailed = 1;
        a->mBufferRemaining = 0;
        return -1;
    }
    a->mWriteState = 0;
    a->mPosition = 0;
    a->mBufferRemaining = 0;
    return 0;
}

u32 func_020d30c0(const u8 *a, u32 b, u32 c, FILE *d) {
    s32 i;
    Unk020f9f98 *m;
    u32 r;
    s32 e;
    if (d == &data_020f123c) {
        i = 3;
    } else if (d == &data_020f1288) {
        i = 4;
    } else {
        i = 5;
    }
    m = &data_020f9f98[i];
    if (func_020c6d70(&m->mUnk_00) == 0) {
        (&data_020f9f50.mUnk_00)[i] = data_020f699c.mUnk_04B->mId;
        (&data_020f9f74.mUnk_00)[i] = 1;
    } else {
        e = (&data_020f9f50.mUnk_00)[i];
        if (e == data_020f699c.mUnk_04B->mId) {
            (&data_020f9f74.mUnk_00)[i]++;
        } else {
            func_020c6ea4(&m->mUnk_00);
            (&data_020f9f50.mUnk_00)[i] = data_020f699c.mUnk_04B->mId;
            (&data_020f9f74.mUnk_00)[i] = 1;
        }
    }
    r = func_020d2df4(a, b, c, d);
    (&data_020f9f74.mUnk_00)[i]--;
    if ((&data_020f9f74.mUnk_00)[i] == 0) {
        func_020c6e34(&m->mUnk_00);
    }
    return r;
}

u32 func_020d2df4(const u8 *a, u32 b, u32 c, FILE *d) {
    u32 t;
    u32 r;
    s32 fp;
    u32 n;
    u8 *p;
    s32 nl;
    u32 *e;
    u8 *buf;
    u32 sz;
    if (fwide(d, 0) == 0) {
        fwide(d, -1);
    }
    t = b * c;
    if (t == 0 || d->mFailed != 0 || d->mKind == 0) {
        return 0;
    }
    if (d->mKind == 2) {
        func_020d350c();
    }
    fp = 1;
    if (d->mNoNewlineConversion != 0) {
        if (d->mBufferMode != 2 && d->mBufferMode != 1) {
            fp = 0;
        }
    }
    if (d->mWriteState == 0 && (d->mWriteMode & 2) != 0) {
        d->mWriteState = 1;
        FileResetBuffer(d);
    }
    if (d->mWriteState != 1) {
        d->mFailed = 1;
        d->mBufferRemaining = 0;
        return 0;
    }
    r = 0;
    if (t != 0 && (d->mBufferNext != d->mBuffer || fp != 0)) {
        d->mBufferRemaining = d->mBufferSize - (d->mBufferNext - d->mBuffer);
        nl = 10;
        e = 0;
        do {
            p = 0;
            n = d->mBufferRemaining;
            if (n > t) {
                n = t;
            }
            if (d->mBufferMode == 1 && n != 0) {
                p = func_020d33d4(a, nl, n);
                if (p != 0) {
                    n = p + 1 - a;
                }
            }
            if (n != 0) {
                func_020d3440(d->mBufferNext, a, n);
                a += n;
                t -= n;
                d->mBufferNext += n;
                d->mBufferRemaining -= n;
            }
            if (d->mBufferRemaining == 0 || p != 0 || d->mBufferMode == 0) {
                if (func_020d2d28(d, e) != 0) {
                    d->mFailed = 1;
                    t = 0;
                    d->mBufferRemaining = 0;
                    break;
                }
            }
            r += n;
        } while (t != 0 && fp != 0);
    }
    if (t != 0 && fp == 0) {
        buf = d->mBuffer;
        sz = d->mBufferSize;
        d->mBuffer = (u8 *) a;
        d->mBufferSize = t;
        d->mBufferNext = (u8 *) a + t;
        if (func_020d2d28(d, &n) != 0) {
            d->mFailed = 1;
            d->mBufferRemaining = 0;
        } else {
            r += n;
        }
        d->mBuffer = buf;
        d->mBufferSize = sz;
        FileResetBuffer(d);
        d->mBufferRemaining = 0;
    }
    if (d->mBufferMode != 2) {
        d->mBufferRemaining = 0;
    }
    return r / b;
}

void func_020d2df0(u8 *a, u32 *b) {}
