#include "main/code_02007484.h"
#include "main/code_020073a0.h"

#pragma thumb off

void DrawOrAddZSort(void *self, s32 sortKey, s32 unused) {
    ZSort *entry = (ZSort *) self;
    if (entry->mAlpha == 31 || entry->mAlpha == 0) {
        entry->vfunc_0c();
    } else {
        entry->mSortKey = sortKey;
        AddZSort(entry);
    }
}
