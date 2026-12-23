#include "Math/map_random.h"
#include "Math/map_random_below.h"
#include "Map/map.h"
#include "Math/random.h"

u32 MapRandomBelow(s32 bound) {
    return RandomBelow(&gMapMgr->mRandom, bound);
}

s32 MapRandomSigned(s32 limit) {
    return RandomSigned(&gMapMgr->mRandom, limit);
}
