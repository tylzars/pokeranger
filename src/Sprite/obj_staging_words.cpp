#include "Sprite/obj_staging_words.h"

#pragma thumb off

ObjSubMgr *gObjSubMgr;
u32 gStagingWordCount;
u32 gStagingWords[0x800];

// Words for a queued load come from a ring buffer that wraps to the start when full.
u32 *TakeStagingWords(u32 count) {
    u32 *words = gStagingWords;
    if (gStagingWordCount + count > 0x800) {
        gStagingWordCount = 0;
    }
    u32 used = gStagingWordCount;
    u32 next = used + count;
    u32 *start = words + used;
    gStagingWordCount = next;
    return start;
}

void ClearBitMask(u32 *usedMask) {
    *usedMask = 0;
}
