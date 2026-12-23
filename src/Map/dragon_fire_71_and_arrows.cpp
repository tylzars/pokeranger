#include "Map/dragon_fire_71_and_arrows.h"
#include "Map/map_arrows.h"

const DragonFireEntry gDragonFireEntriesVolcanoL[19] = {{0x4000, 0}, {0x4004, 0}, {0x4006, 0}, {0x4008, 0}, {0x400b, 0},
                                                        {0x4001, 1}, {0x4005, 1}, {0x4009, 1}, {0x400c, 1}, {0x4002, 2},
                                                        {0x4003, 2}, {0x4007, 2}, {0x400a, 2}, {0x400d, 3}, {0x4011, 3},
                                                        {0x4012, 3}, {0x400e, 4}, {0x4010, 4}, {0x400f, 5}};

#pragma thumb on

void SetMapArrowsHidden(MapArrows *mapArrows, u8 hidden) {
    mapArrows->mHidden = hidden;
}

BOOL IsMapArrowsHidden(MapArrows *mapArrows) {
    return mapArrows->mHidden;
}

const DragonFireEntry *GetDragonFireEntriesVolcanoL() {
    return gDragonFireEntriesVolcanoL;
}

s32 GetDragonFireEntryCountVolcanoL() {
    return 19;
}
