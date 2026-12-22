#include "main/code_0202ac88.h"

#pragma thumb off

Unk020f1984 *data_020f1984;
u32 gStagingWordCount;
u32 data_020f1988[0x800];

// Words for a queued load come from a ring buffer that wraps to the start when full.
u32 *func_0202ac94(u32 count) {
    u32 *words = data_020f1988;
    if (gStagingWordCount + count > 0x800) {
        gStagingWordCount = 0;
    }
    u32 used = gStagingWordCount;
    u32 next = used + count;
    u32 *start = words + used;
    gStagingWordCount = next;
    return start;
}

void func_0202ac88(u32 *usedMask) {
    *usedMask = 0;
}
