#include "main/code_020b20b0.h"
#include "main/code_020b2658.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

void operator delete(void *block) {
    FreeInOwningHeap(gHeapMgr, (u32) block);
}

void FreeBlock(void *block) {
    FreeInOwningHeap(gHeapMgr, (u32) block);
}
