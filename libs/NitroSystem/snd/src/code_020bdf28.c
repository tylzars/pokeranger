#include "code_020bdf28.h"
#include "linked_list_ops.h"
#include "code_020bdd10.h"
#include "code_020bde60.h"
#include "code_020bdd28.h"

NNSSndArcPlayerInfo *ArcGetPlayerInfo(s32 playerNo) {
    NNSSndArc *arc = sCurrent;
    NNSSndArcInfo *info = arc->mInfo;
    NNSSndArcInfo *infoBase;
    u32 offset = info->mPlayerInfoOffset;
    ArcOffsetTable *table = offset == 0 ? 0 : PTR_AT(ArcOffsetTable, info, offset);

    if (table == 0) {
        return 0;
    }
    if (playerNo < 0) {
        return 0;
    }
    if (playerNo >= table->mCount) {
        return 0;
    }
    offset = table->mOffset[playerNo];
    infoBase = arc->mInfo;
    return offset == 0 ? 0 : PTR_AT(NNSSndArcPlayerInfo, infoBase, offset);
}
