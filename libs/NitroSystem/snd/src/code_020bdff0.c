#include "code_020bdff0.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bde60.h"
#include "code_020bdd28.h"

NNSSndArcSeqInfo *ArcGetSeqInfo(s32 seqNo) {
    Unk020f5a6c *arc = sCurrent;
    Unk020f5a6cD *info = arc->mUnk_88;
    Unk020f5a6cD *infoBase;
    u32 offset = info->mUnk_08;
    ArcOffsetTable *table = offset == 0 ? NULL : PTR_AT(ArcOffsetTable, info, offset);

    if (table == NULL) {
        return NULL;
    }
    if (seqNo < 0) {
        return NULL;
    }
    if (seqNo >= table->mCount) {
        return NULL;
    }
    offset = table->mOffset[seqNo];
    infoBase = arc->mUnk_88;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcSeqInfo, infoBase, offset);
}

NNSSndArcSeqArcInfo *ArcGetSeqArcInfo(s32 seqArcNo) {
    Unk020f5a6c *arc = sCurrent;
    Unk020f5a6cD *info = arc->mUnk_88;
    Unk020f5a6cD *infoBase;
    u32 offset = info->mUnk_0c;
    ArcOffsetTable *table = offset == 0 ? NULL : PTR_AT(ArcOffsetTable, info, offset);

    if (table == NULL) {
        return NULL;
    }
    if (seqArcNo < 0) {
        return NULL;
    }
    if (seqArcNo >= table->mCount) {
        return NULL;
    }
    offset = table->mOffset[seqArcNo];
    infoBase = arc->mUnk_88;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcSeqArcInfo, infoBase, offset);
}

NNSSndArcBankInfo *ArcGetBankInfo(s32 bankNo) {
    Unk020f5a6c *arc = sCurrent;
    Unk020f5a6cD *info = arc->mUnk_88;
    Unk020f5a6cD *infoBase;
    u32 offset = info->mUnk_10;
    ArcOffsetTable *table = offset == 0 ? NULL : PTR_AT(ArcOffsetTable, info, offset);

    if (table == NULL) {
        return NULL;
    }
    if (bankNo < 0) {
        return NULL;
    }
    if (bankNo >= table->mCount) {
        return NULL;
    }
    offset = table->mOffset[bankNo];
    infoBase = arc->mUnk_88;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcBankInfo, infoBase, offset);
}

NNSSndArcWaveArcInfo *ArcGetWaveArcInfo(s32 waveArcNo) {
    Unk020f5a6c *arc = sCurrent;
    Unk020f5a6cD *info = arc->mUnk_88;
    Unk020f5a6cD *infoBase;
    u32 offset = info->mUnk_14;
    ArcOffsetTable *table = offset == 0 ? NULL : PTR_AT(ArcOffsetTable, info, offset);

    if (table == NULL) {
        return NULL;
    }
    if (waveArcNo < 0) {
        return NULL;
    }
    if (waveArcNo >= table->mCount) {
        return NULL;
    }
    offset = table->mOffset[waveArcNo];
    infoBase = arc->mUnk_88;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcWaveArcInfo, infoBase, offset);
}
