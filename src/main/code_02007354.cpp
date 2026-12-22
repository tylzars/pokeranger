#include "main/code_02007354.h"
#include "main/code_020071b0.h"

#pragma thumb off

void RemoveZSort(ZSort *entry) {
    if (entry->mUnk_04 != NULL) {
        entry->mUnk_04->mUnk_08 = entry->mUnk_08;
    }
    if (entry->mUnk_08 != NULL) {
        entry->mUnk_08->mUnk_04 = entry->mUnk_04;
    }
    if (data_020f1894 == entry) {
        data_020f1894 = entry->mUnk_04;
    }
    entry->mUnk_04 = entry->mUnk_08 = NULL;
}
