#include "main/code_0209aaf8.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201ce4c.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201c968.h"

#pragma thumb on

// Unknown indexes count as main screen.
BOOL IsMainScreenBg(u32 bgIndex) {
    switch (bgIndex) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 8:
            return TRUE;
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
            return FALSE;
        default:
            return TRUE;
    }
}

RegionBlock *AllocBgCharsBlock(u32 bgIndex, u32 size) {
    switch (bgIndex) {
        case 0:
        case 1:
        case 2:
        case 3:
            return AllocInMainRegion(gRegionAllocator, bgIndex, size, 0x20);
        case 4:
        case 5:
        case 6:
        case 7:
            return AllocInSubRegion(gRegionAllocator, bgIndex - 4, size, 0x20);
        case 8:
        case 9:
        default:
            return NULL;
    }
}

void FreeBgCharsBlock(u32 bgIndex, HeapBlock **block) {
    switch (bgIndex) {
        case 0:
        case 1:
        case 2:
        case 3:
            FreeMainRegionBlock(gRegionAllocator, block);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            FreeSubRegionBlock(gRegionAllocator, block);
            break;
        case 8:
        case 9:
            break;
    }
}
