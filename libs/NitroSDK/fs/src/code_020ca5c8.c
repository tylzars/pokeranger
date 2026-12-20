#include "code_020ca5c8.h"
#include "code_020cbe2c.h"
#include "archive_load_and_table_reading.h"
#include "callees_020ca000.h"

extern u8 data_020f11d8[];

void func_020cadf0(Unk020ca5c8 *a, void *b, u32 c) {
    FSArchive *d;
    s32 e;
    u32 g;

    d = a->mUnk_00;
    d->mFlag |= 0x200;
    e = d->mTable(d, b, a->mUnk_04, c);
    switch (e) {
        case 0:
        case 1:
            d->mFlag &= ~0x200;
            break;
        case 6:
            g = OS_DisableInterrupts();
            if (d->mFlag & 0x200) {
                do {
                    func_020c6418(&d->mSyncQ);
                } while (d->mFlag & 0x200);
            }
            OS_RestoreInterrupts(g);
            break;
    }
    a->mUnk_04 += c;
}

s32 func_020cadbc(FSFile *a, u32 b) {
    a->mStat |= 4;
    a->mArg.h.mArc = a->mArc;
    a->mArg.h.mPos = 0;
    a->mArg.h.mIndex = 0;
    a->mArg.h.mOwnId = b;
    return func_020ca33c(a, 2);
}

// non-matching: regs, sched: the first parameter is moved to ip and the loaded pointer is in r0, where the pointer is
// in lr and the parameter stays in r0; the load of the last argument at +0x20 is after the add
s32 func_020cad84(FSFile *a) {
    FSArchive *b;
    u32 c;
    u32 d;

    c = a->mPosition;
    d = a->mArg.w.mUnk_08;
    b = a->mArc;
    a->mPosition = c + d;
    return b->mRead(b, (void *) a->mArg.w.mUnk_00, c, d);
}

// non-matching: regs, sched: the first parameter is moved to ip and the loaded pointer is in r0, where the pointer is
// in lr and the parameter stays in r0; the load of the last argument at +0x20 is after the add
s32 func_020cad4c(FSFile *a) {
    FSArchive *b;
    u32 c;
    u32 d;

    c = a->mPosition;
    d = a->mArg.w.mUnk_08;
    b = a->mArc;
    a->mPosition = c + d;
    return b->mWrite(b, (const void *) a->mArg.w.mUnk_00, c, d);
}

s32 func_020cacb4(FSFile *a) {
    FSArchive *c;
    FileCommandData *b;
    struct {
        u32 mUnk_00;
        u16 mUnk_04;
        u16 mUnk_06;
    } d;
    Unk020ca5c8 e;

    c = a->mArc;
    b = &a->mArg;
    e.mUnk_00 = c;
    e.mUnk_04 = c->mFnt + b->h.mOwnId * 8;
    func_020cadf0(&e, &d, 8);
    a->mProp = *b;
    if (b->h.mIndex == 0 && b->h.mPos == 0) {
        a->mProp.h.mIndex = d.mUnk_04;
        a->mProp.h.mPos = c->mFnt + d.mUnk_00;
    }
    a->mPosition = d.mUnk_06 & 0xfff;
    return 0;
}

s32 func_020caba4(FSFile *a) {
    struct FSDirEntry *b;
    u8 c;
    u16 d;
    Unk020ca5c8 e;

    b = a->mArg.e.mEntry;
    e.mUnk_00 = a->mArc;
    e.mUnk_04 = a->mProp.h.mPos;
    func_020cadf0(&e, &c, 1);
    b->mUnk_10 = c & 0x7f;
    b->mUnk_0c = (c >> 7) & 1;
    if (b->mUnk_10 == 0) {
        return 1;
    }
    if (a->mArg.w.mUnk_04 != 0) {
        e.mUnk_04 += b->mUnk_10;
    } else {
        func_020cadf0(&e, b->mUnk_14, b->mUnk_10);
        b->mUnk_14[b->mUnk_10] = 0;
    }
    if (b->mUnk_0c != 0) {
        func_020cadf0(&e, &d, 2);
        b->mUnk_00.h.mArc = a->mArc;
        b->mUnk_00.h.mOwnId = d & 0xfff;
        b->mUnk_00.h.mIndex = 0;
        b->mUnk_00.h.mPos = 0;
    } else {
        b->mUnk_00.d.mId.mArc = a->mArc;
        b->mUnk_00.d.mId.mFileId = a->mProp.h.mIndex;
        a->mProp.h.mIndex = a->mProp.h.mIndex + 1;
    }
    a->mProp.h.mPos = e.mUnk_04;
    return 0;
}

// non-matching: size, frame: 12 bytes smaller; fp holds sp+8 where it should hold sp+28 (sp+8 is then formed by add at
// each use); the separator tests at +0x48 branch where movne sets r0; the loop jumps back from +0x7c where it should
// jump into its test
s32 func_020ca988(FSFile *a) {
    struct FSDirEntry b;
    u32 c;
    u32 k;
    const u8 *d;
    u32 g;
    s32 h;
    u8 m;
    u32 n;

    c = a->mFindDirectory;
    d = a->mPath;
    func_020ca33c(a, 2);
    m = *d;
    if (m != 0) {
        k = 2;
        do {
            h = 0;
            while (1) {
                g = d[h];
                n = g != 0 && g != 0x2f && g != 0x5c;
                if (n == 0) {
                    break;
                }
                h++;
            }
            if (g != 0 || c != 0) {
                g = 1;
            }
            if (h == 0) {
                return 1;
            }
            if (m == 0x2e) {
                if (h == 1) {
                    d += 1;
                    goto next;
                }
                if (h == 2 && d[1] == 0x2e) {
                    if (a->mProp.h.mOwnId != 0) {
                        func_020cadbc(a, a->mPosition);
                    }
                    d += 2;
                    goto next;
                }
            }
            if (h > 0x7f) {
                return 1;
            }
            do {
                a->mArg.e.mEntry = &b;
                a->mArg.e.mSkipString = 0;
                if (func_020ca33c(a, 3) != 0) {
                    return 1;
                }
            } while (g != b.mUnk_0c || h != b.mUnk_10 || FSi_StrNICmp(d, b.mUnk_14, h) != 0);
            if (g != 0) {
                a->mArg = b.mUnk_00;
                d += h;
                func_020ca33c(a, k);
            } else {
                if (c != 0) {
                    return 1;
                }
                a->mResult->w.mUnk_00 = b.mUnk_00.w.mUnk_00;
                a->mResult->w.mUnk_04 = b.mUnk_00.w.mUnk_04;
                return 0;
            }
        next:
            d += (*d != 0) ? 1 : 0;
            m = *d;
        } while (m != 0);
    }
    if (c == 0) {
        return 1;
    }
    *a->mResult = a->mProp;
    return 0;
}

// non-matching: size, frame: 12 bytes smaller; the two values loaded from the stack and from +0x20 are in r4 and r5,
// swapped, from +0x3c on; the first value of the name length chain is set with mov r9, #n, not add r9, r1, #n (mov r1,
// #0 first)
s32 func_020ca5c8(FSFile *a) {
    struct FSDirEntry b;
    FSFile g;
    FSArchive *c;
    FileCommandData *d;
    u32 e;
    u32 h;
    u32 k;
    u32 m;
    u32 n;
    u8 *p;
    u32 q;

    c = a->mArc;
    d = &a->mArg;
    func_020cbe2c(&g);
    g.mArc = a->mArc;
    if (((a->mStat & 0x20) ? 1 : 0) != 0) {
        h = a->mProp.h.mOwnId;
        e = 0x10000;
    } else {
        e = a->mProp.w.mUnk_00;
        if (d->b.mTotalLen != 0) {
            h = d->b.mDirId;
        } else {
            k = 0;
            m = 0;
            h = 0x10000;
            do {
                func_020cadbc(&g, k);
                if (k == 0) {
                    m = g.mPosition;
                }
                g.mArg.w.mUnk_00 = (u32) &b;
                g.mArg.w.mUnk_04 = 1;
                if (func_020ca33c(&g, 3) == 0) {
                    do {
                        if (b.mUnk_0c == 0 && b.mUnk_00.w.mUnk_04 == e) {
                            h = g.mProp.h.mOwnId;
                            break;
                        }
                    } while (func_020ca33c(&g, 3) == 0);
                }
                if (h != 0x10000) {
                    break;
                }
                k++;
            } while (k < m);
        }
    }
    if (h == 0x10000) {
        d->b.mTotalLen = 0;
        return 1;
    }
    if (d->b.mTotalLen == 0) {
        if (c->mName <= 0xff) {
            m = 1;
        } else if (c->mName <= 0xff00) {
            m = 2;
        } else {
            m = 3;
        }
        m += 2;
        if (e != 0x10000) {
            m += b.mUnk_10;
        }
        k = h;
        if (h != 0) {
            func_020cadbc(&g, h);
            do {
                func_020cadbc(&g, g.mPosition);
                g.mArg.w.mUnk_00 = (u32) &b;
                g.mArg.w.mUnk_04 = 1;
                if (func_020ca33c(&g, 3) == 0) {
                    do {
                        if (b.mUnk_0c != 0 && b.mUnk_00.h.mOwnId == k) {
                            m += b.mUnk_10 + 1;
                            break;
                        }
                    } while (func_020ca33c(&g, 3) == 0);
                }
                k = g.mProp.h.mOwnId;
            } while (k != 0);
        }
        d->b.mTotalLen = m + 1;
        d->b.mDirId = h;
    }
    p = d->b.mBuf;
    if (p == 0) {
        return 0;
    }
    q = d->b.mTotalLen;
    if (d->b.mBufLen < q) {
        return 1;
    }
    m = 0;
    if (c->mName <= 0xff) {
        n = 1;
    } else if (c->mName <= 0xff00) {
        n = 2;
    } else {
        n = 3;
    }
    MI_CpuCopy8(c, p, n);
    MI_CpuCopy8(data_020f11d8, p + (m + n), 2);
    func_020cadbc(&g, h);
    if (e != 0x10000) {
        g.mArg.w.mUnk_00 = (u32) &b;
        g.mArg.w.mUnk_04 = 0;
        if (func_020ca33c(&g, 3) == 0) {
            do {
                if (b.mUnk_0c == 0 && b.mUnk_00.w.mUnk_04 == e) {
                    break;
                }
            } while (func_020ca33c(&g, 3) == 0);
        }
        e = b.mUnk_10 + 1;
        MI_CpuCopy8(b.mUnk_14, p + q - e, e);
        q -= e;
    } else {
        p[q - 1] = 0;
        q -= 1;
    }
    if (h != 0) {
        do {
            func_020cadbc(&g, g.mPosition);
            p[q - 1] = 0x2f;
            q -= 1;
            g.mArg.w.mUnk_00 = (u32) &b;
            g.mArg.w.mUnk_04 = 0;
            if (func_020ca33c(&g, 3) == 0) {
                do {
                    if (b.mUnk_0c != 0 && b.mUnk_00.h.mOwnId == h) {
                        h = b.mUnk_10;
                        MI_CpuCopy8(b.mUnk_14, p + q - h, h);
                        q -= h;
                        break;
                    }
                } while (func_020ca33c(&g, 3) == 0);
            }
            h = g.mProp.h.mOwnId;
        } while (h != 0);
    }
    return 0;
}
