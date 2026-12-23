#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Message/text_printer.h"
#include "Memory/heap_find_and_current_alloc.h"
#include "Mode/game_main_loop.h"
#include "Memory/heap_mgr.h"

#pragma thumb off

void *operator new(unsigned long size) {
    void *block = AllocFromCurrentHeap(gHeapMgr, size);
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

void operator delete(void *block) {
    gHeapMgr->FreeInOwningHeap((u32) block);
}

void FreeBlock(void *block) {
    gHeapMgr->FreeInOwningHeap((u32) block);
}

#pragma thumb on
