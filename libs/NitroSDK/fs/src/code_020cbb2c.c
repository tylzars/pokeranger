#include "code_020cbb2c.h"
#include "code_020cb358.h"
#include "code_020cbe2c.h"
#include "file_archive_access_2.h"
#include "file_archive_access_7.h"

extern Unk020f88cc data_020f88cc;

u32 func_020cbccc(FSFile *a, const u8 *b, void *c, void *d) {
    FileCommandData e;
    FSArchive *g;
    s32 h;

    if (b[0] == '/' || b[0] == '\\') {
        e.h.mArc = data_020f88cc.h.mArc;
        e.h.mOwnId = 0;
        e.h.mPos = 0;
        e.h.mIndex = 0;
        b++;
    } else {
        e = data_020f88cc;
        for (h = 0; h <= 3; h++) {
            if (b[h] == 0 || b[h] == '/' || b[h] == '\\') {
                break;
            }
            if (b[h] == ':') {
                g = FS_FindArchive(b, h);
                if (g == 0) {
                    return 0;
                }
                if (((g->mFlag & 2) ? 1 : 0) == 0) {
                    return 0;
                }
                e.h.mArc = g;
                e.h.mPos = 0;
                e.h.mIndex = 0;
                e.h.mOwnId = 0;
                b += h + 1;
                if (b[0] == '/' || b[0] == '\\') {
                    b++;
                }
                break;
            }
        }
    }
    a->mArc = e.h.mArc;
    a->mPath = b;
    a->mArg = e;
    if (d != 0) {
        a->mFindDirectory = 1;
        a->mResult = d;
    } else {
        a->mFindDirectory = 0;
        a->mResult = c;
    }
    return func_020cb380(a, 4);
}

// non-matching: regs, sched: the length copy is in r5 and the last argument copy in r6, swapped; the mov r6, r3 is at
// +0x1c, not at +0x34
s32 func_020cbc44(FSFile *a, void *b, s32 c, u32 d) {
    s32 g;
    u32 h;
    u32 e;

    e = a->mPosition;
    g = c;
    a->mArg.w.mUnk_00 = (u32) b;
    if (g > (s32) (a->mProp.p.mUnk_08 - e)) {
        g = a->mProp.p.mUnk_08 - e;
    }
    if (g < 0) {
        g = 0;
    }
    a->mArg.w.mUnk_04 = c;
    h = d;
    a->mArg.w.mUnk_08 = g;
    if (h == 0) {
        a->mStat |= 4;
    }
    func_020cb380(a, 0);
    if (h == 0) {
        if (FS_WaitAsync(a) != 0) {
            g = a->mPosition - e;
        } else {
            g = -1;
        }
    }
    return g;
}

// non-matching: frame: the stack frame is 4 bytes larger (add sp, sp, #4 more) because the local file object is 4 bytes
// larger
u32 func_020cbc00(FSFileID *a, const u8 *b) {
    FSFile f;

    func_020cbe2c(&f);
    return func_020cbccc(&f, b, a, 0) != 0;
}

u32 func_020cbba8(FSFile *a, FSArchive *b, u32 c, u32 d, u32 e) {
    a->mArc = b;
    a->mArg.w.mUnk_08 = e;
    a->mArg.w.mUnk_00 = c;
    a->mArg.w.mUnk_04 = d;
    if (func_020cb380(a, 7) == 0) {
        return 0;
    }
    a->mStat |= 0x10;
    a->mStat &= ~0x20;
    return 1;
}

u32 func_020cbb2c(FSFile *a, FSFileID b) {
    if (b.mArc == 0) {
        return 0;
    }
    a->mArc = b.mArc;
    a->mArg.d.mId = b;
    if (func_020cb380(a, 6) == 0) {
        return 0;
    }
    a->mStat |= 0x10;
    a->mStat &= ~0x20;
    return 1;
}
