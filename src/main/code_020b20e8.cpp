#include "main/code_020b20e8.h"
#include "main/code_02096248.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

void *operator new(unsigned long size) {
    FontData *block = (FontData *) AllocFromCurrentHeap(gHeapMgr, size);
    if (block == NULL) {
        *(s32 *) 0 = 0;
    }
    return block;
}

void *AllocBlock(u32 size) {
    void *block = AllocFromCurrentHeap(gHeapMgr, size);
    if (block == NULL) {
        *(s32 *) 0 = 0;
    }
    return block;
}
