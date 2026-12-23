#include "Map/dragon_fire_71_and_arrows.h"
#include "Map/map_arrows.h"

#pragma thumb on

void SetMapArrowsHidden(MapArrows *mapArrows, u8 hidden) {
    mapArrows->mHidden = hidden;
}

BOOL IsMapArrowsHidden(MapArrows *mapArrows) {
    return mapArrows->mHidden;
}
