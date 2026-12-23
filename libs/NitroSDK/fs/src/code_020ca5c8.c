#include "code_020ca5c8.h"
#include "code_020cbe2c.h"
#include "archive_load_and_table_reading.h"
#include "callees_020ca000.h"

void CopyArchiveTableBytes(SyncReadParam *a, void *b, u32 c) {
    FSArchive *d;
    s32 e;
    u32 g;

    d = a->mArc;
    d->mFlag |= 0x200;
    e = d->mTable(d, b, a->mPos, c);
    switch (e) {
        case 0:
        case 1:
            d->mFlag &= ~0x200;
            break;
        case 6:
            g = OS_DisableInterrupts();
            if (d->mFlag & 0x200) {
                do {
                    SleepThread(&d->mSyncQ);
                } while (d->mFlag & 0x200);
            }
            OS_RestoreInterrupts(g);
            break;
    }
    a->mPos += c;
}

s32 SetFileDirectoryByNumber(FSFile *a, u32 b) {
    a->mStat |= 4;
    a->mArg.h.mArc = a->mArc;
    a->mArg.h.mPos = 0;
    a->mArg.h.mIndex = 0;
    a->mArg.h.mOwnId = b;
    return TranslateCommand(a, 2);
}

s32 ReadAtFilePosition(FSFile *a) {
    FSArchive *b;
    u32 c;
    u32 d;
    u32 e;
    c = a->mPosition;
    d = a->mArg.w.mUnk_08;
    b = a->mArc;
    e = a->mArg.w.mUnk_00;
    a->mPosition = c + d;
    return b->mRead(b, (void *) e, c, d);
}

s32 WriteAtFilePosition(FSFile *a) {
    FSArchive *b;
    u32 c;
    u32 d;
    u32 e;
    c = a->mPosition;
    d = a->mArg.w.mUnk_08;
    b = a->mArc;
    e = a->mArg.w.mUnk_00;
    a->mPosition = c + d;
    return b->mWrite(b, (const void *) e, c, d);
}

s32 SetFileDirectory(FSFile *a) {
    FSArchive *c;
    FileCommandData *b;
    struct {
        u32 mUnk_00;
        u16 mUnk_04;
        u16 mUnk_06;
    } d;
    SyncReadParam e;

    c = a->mArc;
    b = &a->mArg;
    e.mArc = c;
    e.mPos = c->mFnt + b->h.mOwnId * 8;
    CopyArchiveTableBytes(&e, &d, 8);
    a->mProp = *b;
    if (b->h.mIndex == 0 && b->h.mPos == 0) {
        a->mProp.h.mIndex = d.mUnk_04;
        a->mProp.h.mPos = c->mFnt + d.mUnk_00;
    }
    a->mPosition = d.mUnk_06 & 0xfff;
    return 0;
}

s32 ReadNextDirectoryItem(FSFile *a) {
    struct FSDirEntry *b;
    u8 c;
    u16 d;
    SyncReadParam e;

    b = a->mArg.e.mEntry;
    e.mArc = a->mArc;
    e.mPos = a->mProp.h.mPos;
    CopyArchiveTableBytes(&e, &c, 1);
    b->mUnk_10 = c & 0x7f;
    b->mUnk_0c = (c >> 7) & 1;
    if (b->mUnk_10 == 0) {
        return 1;
    }
    if (a->mArg.w.mUnk_04 != 0) {
        e.mPos += b->mUnk_10;
    } else {
        CopyArchiveTableBytes(&e, b->mUnk_14, b->mUnk_10);
        b->mUnk_14[b->mUnk_10] = 0;
    }
    if (b->mUnk_0c != 0) {
        CopyArchiveTableBytes(&e, &d, 2);
        b->mUnk_00.h.mArc = a->mArc;
        b->mUnk_00.h.mOwnId = d & 0xfff;
        b->mUnk_00.h.mIndex = 0;
        b->mUnk_00.h.mPos = 0;
    } else {
        b->mUnk_00.d.mId.mArc = a->mArc;
        b->mUnk_00.d.mId.mFileId = a->mProp.h.mIndex;
        a->mProp.h.mIndex = a->mProp.h.mIndex + 1;
    }
    a->mProp.h.mPos = e.mPos;
    return 0;
}

s32 FindEntryByPath(FSFile *a) {
    struct FSDirEntry b;
    u32 c;
    u32 k;
    const u8 *d;
    u32 g;
    s32 h;
    u8 m;

    c = a->mFindDirectory;
    d = a->mPath;
    TranslateCommand(a, 2);
    m = *d;
    if (m != 0) {
        k = 2;
        do {
            for (h = 0; g = d[h], g != 0 && (g != 0x2f && g != 0x5c); h++) {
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
                if ((h == 2) & (d[1] == 0x2e)) {
                    if (a->mProp.h.mOwnId != 0) {
                        SetFileDirectoryByNumber(a, a->mPosition);
                    }
                    d += 2;
                    goto next;
                }
            }
            if (h > 0x7f) {
                return 1;
            }
            a->mArg.e.mEntry = &b;
            a->mArg.e.mSkipString = 0;
            do {
                if (TranslateCommand(a, 3) != 0) {
                    return 1;
                }
            } while (g != b.mUnk_0c || h != b.mUnk_10 || FSi_StrNICmp(d, b.mUnk_14, h) != 0);
            if (g != 0) {
                a->mArg = b.mUnk_00;
                d += h;
                TranslateCommand(a, k);
            } else {
                if (c != 0) {
                    return 1;
                }
                a->mResult->d.mId = b.mUnk_00.d.mId;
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

s32 BuildFullPath(FSFile *a) {
    struct FSDirEntry b;
    Unk020ca5c8A g;
    FSArchive *c;
    FileCommandData *d;
    u32 h;
    u32 e;
    u32 k;
    u32 m;
    u32 o;
    u32 n;
    u8 *p;
    u32 q;

    c = a->mArc;
    d = &a->mArg;
    InitFile((FSFile *) &g);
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
                SetFileDirectoryByNumber((FSFile *) &g, k);
                if (k == 0) {
                    m = g.mPosition;
                }
                g.mArg.e.mEntry = &b;
                g.mArg.e.mSkipString = 1;
                if (TranslateCommand((FSFile *) &g, 3) == 0) {
                    do {
                        if (b.mUnk_0c == 0 && b.mUnk_00.w.mUnk_04 == e) {
                            h = g.mProp.h.mOwnId;
                            break;
                        }
                    } while (TranslateCommand((FSFile *) &g, 3) == 0);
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
        m = 0;
        if (c->mName <= 0xff) {
            m += 1;
        } else if (c->mName <= 0xff00) {
            m += 2;
        } else {
            m += 3;
        }
        m += 2;
        if (e != 0x10000) {
            m += b.mUnk_10;
        }
        k = h;
        if (h != 0) {
            SetFileDirectoryByNumber((FSFile *) &g, h);
            do {
                SetFileDirectoryByNumber((FSFile *) &g, g.mPosition);
                g.mArg.e.mEntry = &b;
                g.mArg.e.mSkipString = 1;
                if (TranslateCommand((FSFile *) &g, 3) == 0) {
                    do {
                        if (b.mUnk_0c != 0 && b.mUnk_00.h.mOwnId == k) {
                            m += b.mUnk_10 + 1;
                            break;
                        }
                    } while (TranslateCommand((FSFile *) &g, 3) == 0);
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
    o = 0;
    if (c->mName <= 0xff) {
        n = 1;
    } else if (c->mName <= 0xff00) {
        n = 2;
    } else {
        n = 3;
    }
    MI_CpuCopy8(c, p, n);
    o += n;
    MI_CpuCopy8(":/", p + o, 2);
    SetFileDirectoryByNumber((FSFile *) &g, h);
    if (e != 0x10000) {
        g.mArg.e.mEntry = &b;
        g.mArg.e.mSkipString = 0;
        if (TranslateCommand((FSFile *) &g, 3) == 0) {
            do {
                if (b.mUnk_0c == 0 && b.mUnk_00.w.mUnk_04 == e) {
                    break;
                }
            } while (TranslateCommand((FSFile *) &g, 3) == 0);
        }
        e = b.mUnk_10 + 1;
        MI_CpuCopy8(b.mUnk_14, p + q - e, e);
        q -= e;
    } else {
        *(p + q - 1) = 0;
        q -= 1;
    }
    if (h != 0) {
        do {
            SetFileDirectoryByNumber((FSFile *) &g, g.mPosition);
            g.mArg.e.mEntry = &b;
            g.mArg.e.mSkipString = 0;
            *(p + q - 1) = 0x2f;
            q -= 1;
            if (TranslateCommand((FSFile *) &g, 3) == 0) {
                do {
                    if (b.mUnk_0c != 0 && b.mUnk_00.h.mOwnId == h) {
                        n = b.mUnk_10;
                        MI_CpuCopy8(b.mUnk_14, p + q - n, n);
                        q -= n;
                        break;
                    }
                } while (TranslateCommand((FSFile *) &g, 3) == 0);
            }
            h = g.mProp.h.mOwnId;
        } while (h != 0);
    }
    return 0;
}
