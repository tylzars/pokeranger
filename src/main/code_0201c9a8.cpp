#include "main/code_0201c9a8.h"

#pragma thumb on

RegionBlock *func_0201c9b8(RegionAllocator *a, s32 b, u32 c, u32 d) {
    return AllocInRegion(a, b, c, d);
}

RegionBlock *func_0201c9a8(RegionAllocator *a, s32 b, u32 c, u32 d) {
    return AllocInRegion(a, b + 4, c, d);
}
