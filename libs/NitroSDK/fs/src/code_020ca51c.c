#include "code_020ca51c.h"
#include "code_020ca33c.h"
#include "code_020ca5c8.h"

s32 func_020ca54c(FSFile *a) {
    u32 b[2];
    Unk020ca5c8 c;
    FSArchive *d = a->mArc;
    u32 e = a->mArg.w.mUnk_04;
    u32 f = e << 3;

    if (f >= d->mFatSize) {
        return 1;
    }
    c.mUnk_00 = d;
    c.mUnk_04 = d->mFat + f;
    func_020cadf0(&c, b, 8);
    a->mArg.w.mUnk_00 = b[0];
    a->mArg.w.mUnk_04 = b[1];
    a->mArg.w.mUnk_08 = e;
    return func_020ca33c(a, 7);
}

s32 func_020ca524(FSFile *a) {
    a->mProp.w.mUnk_04 = a->mArg.w.mUnk_00;
    a->mPosition = a->mArg.w.mUnk_00;
    a->mProp.w.mUnk_08 = a->mArg.w.mUnk_04;
    a->mProp.w.mUnk_00 = a->mArg.w.mUnk_08;
    return 0;
}

s32 func_020ca51c(FSFile *a) {
    return 0;
}
