#include "code_020bde60.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bdd28.h"

NNSSndArcGroupInfo *ArcGetGroupInfo(s32 groupNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mGroupInfoOffset;
    ArcOffsetTable *table = offset == 0 ? 0 : PTR_AT(ArcOffsetTable, info, offset);

    if (table == 0) {
        return 0;
    }
    if (groupNo < 0) {
        return 0;
    }
    if (groupNo >= table->mCount) {
        return 0;
    }
    offset = table->mOffset[groupNo];
    infoBase = arc->mInfo;
    return offset == 0 ? 0 : PTR_AT(NNSSndArcGroupInfo, infoBase, offset);
}
