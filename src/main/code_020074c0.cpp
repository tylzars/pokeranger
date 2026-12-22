#include "main/code_020074c0.h"

#pragma thumb off

void ResetZSort(ZSort *entry) {
    entry->mUnk_2c = -1;
    func_02007330(&entry->mUnk_0c);
    entry->mUnk_08 = NULL;
    entry->mUnk_04 = entry->mUnk_08;
}
