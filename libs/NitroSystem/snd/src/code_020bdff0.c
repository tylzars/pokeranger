#include "code_020bdff0.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bde60.h"
#include "code_020bdd28.h"

NNSSndArcSeqInfo *func_020be11c(s32 a) {
    Unk020f5a6c *p = sCurrent;
    Unk020f5a6cD *d = p->mUnk_88;
    Unk020f5a6cD *d2;
    u32 o = d->mUnk_08;
    ArcOffsetTable *t = o == 0 ? 0 : PTR_AT(ArcOffsetTable, d, o);

    if (t == 0) {
        return 0;
    }
    if (a < 0) {
        return 0;
    }
    if (a >= t->mCount) {
        return 0;
    }
    o = t->mOffset[a];
    d2 = p->mUnk_88;
    return o == 0 ? 0 : PTR_AT(NNSSndArcSeqInfo, d2, o);
}

NNSSndArcSeqArcInfo *func_020be0b8(s32 a) {
    Unk020f5a6c *p = sCurrent;
    Unk020f5a6cD *d = p->mUnk_88;
    Unk020f5a6cD *d2;
    u32 o = d->mUnk_0c;
    ArcOffsetTable *t = o == 0 ? 0 : PTR_AT(ArcOffsetTable, d, o);

    if (t == 0) {
        return 0;
    }
    if (a < 0) {
        return 0;
    }
    if (a >= t->mCount) {
        return 0;
    }
    o = t->mOffset[a];
    d2 = p->mUnk_88;
    return o == 0 ? 0 : PTR_AT(NNSSndArcSeqArcInfo, d2, o);
}

NNSSndArcBankInfo *func_020be054(s32 a) {
    Unk020f5a6c *p = sCurrent;
    Unk020f5a6cD *d = p->mUnk_88;
    Unk020f5a6cD *d2;
    u32 o = d->mUnk_10;
    ArcOffsetTable *t = o == 0 ? 0 : PTR_AT(ArcOffsetTable, d, o);

    if (t == 0) {
        return 0;
    }
    if (a < 0) {
        return 0;
    }
    if (a >= t->mCount) {
        return 0;
    }
    o = t->mOffset[a];
    d2 = p->mUnk_88;
    return o == 0 ? 0 : PTR_AT(NNSSndArcBankInfo, d2, o);
}

NNSSndArcWaveArcInfo *func_020bdff0(s32 a) {
    Unk020f5a6c *p = sCurrent;
    Unk020f5a6cD *d = p->mUnk_88;
    Unk020f5a6cD *d2;
    u32 o = d->mUnk_14;
    ArcOffsetTable *t = o == 0 ? 0 : PTR_AT(ArcOffsetTable, d, o);

    if (t == 0) {
        return 0;
    }
    if (a < 0) {
        return 0;
    }
    if (a >= t->mCount) {
        return 0;
    }
    o = t->mOffset[a];
    d2 = p->mUnk_88;
    return o == 0 ? 0 : PTR_AT(NNSSndArcWaveArcInfo, d2, o);
}
