#include "code_020bdec4.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"
#include "code_020bdd10.h"
#include "code_020bde60.h"
#include "code_020bdd28.h"

void *GetStrmPlayerInfo(s32 playerNo) {
    Unk020f5a6c *arc = sCurrent;
    Unk020f5a6cD *info = arc->mUnk_88;
    Unk020f5a6cD *infoBase;
    u32 offset = info->mUnk_20;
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
    infoBase = arc->mUnk_88;
    return offset == 0 ? 0 : PTR_AT(void, infoBase, offset);
}
