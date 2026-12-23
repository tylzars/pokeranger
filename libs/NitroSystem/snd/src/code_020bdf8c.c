#include "code_020bdf8c.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bde60.h"
#include "code_020bdd28.h"

StrmInfo *GetStrmInfo(s32 strmNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mUnk_24;
    ArcOffsetTable *table = offset == 0 ? 0 : PTR_AT(ArcOffsetTable, info, offset);

    if (table == 0) {
        return 0;
    }
    if (strmNo < 0) {
        return 0;
    }
    if (strmNo >= table->mCount) {
        return 0;
    }
    offset = table->mOffset[strmNo];
    infoBase = arc->mInfo;
    return offset == 0 ? 0 : PTR_AT(StrmInfo, infoBase, offset);
}
