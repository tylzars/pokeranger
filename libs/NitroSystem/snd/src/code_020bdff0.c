#include "code_020bdff0.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bde60.h"
#include "code_020bdd28.h"

NNSSndArcSeqInfo *ArcGetSeqInfo(s32 seqNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mSeqOffset;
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
    infoBase = arc->mInfo;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcSeqInfo, infoBase, offset);
}

NNSSndArcSeqArcInfo *ArcGetSeqArcInfo(s32 seqArcNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mSeqArcOffset;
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
    infoBase = arc->mInfo;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcSeqArcInfo, infoBase, offset);
}

NNSSndArcBankInfo *ArcGetBankInfo(s32 bankNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mBankOffset;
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
    infoBase = arc->mInfo;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcBankInfo, infoBase, offset);
}

NNSSndArcWaveArcInfo *ArcGetWaveArcInfo(s32 waveArcNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mWaveArcOffset;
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
    infoBase = arc->mInfo;
    return offset == 0 ? NULL : PTR_AT(NNSSndArcWaveArcInfo, infoBase, offset);
}
