#include "main/code_020074c0.h"

#pragma thumb off

void ResetZSort(ZSort *entry) {
    entry->mPolygonId = -1;
    ClearPolygonAttr(&entry->mAttr);
    entry->mPrev = NULL;
    entry->mNext = entry->mPrev;
}
