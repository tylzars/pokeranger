#include "main/code_02007484.h"
#include "main/code_020073a0.h"

#pragma thumb off

void func_02007484(void *self, s32 sortKey, s32 unused) {
    ZSort *entry = (ZSort *) self;
    if (entry->mUnk_20 == 31 || entry->mUnk_20 == 0) {
        entry->vfunc_0c();
    } else {
        entry->mUnk_28 = sortKey;
        AddZSort(entry);
    }
}
