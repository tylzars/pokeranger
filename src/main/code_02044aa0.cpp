#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_02047210.h"
#include "main/code_020b2bb8.h"

u32 MapRandomBelow(s32 bound) {
    return RandomBelow(&gMapMgr->mRandom, bound);
}

s32 MapRandomSigned(s32 limit) {
    return RandomSigned(&gMapMgr->mRandom, limit);
}
