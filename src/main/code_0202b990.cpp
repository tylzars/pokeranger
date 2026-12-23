#include "main/code_0202b990.h"
#include "main/code_0202c330.h"

#pragma thumb off

u16 *GetBgScreenRow(Bg *background, s32 row) {
    return background->mScreenMap + (row << 5);
}

u16 *GetBgWideScreenRow(Bg *background, s32 row) {
    return background->mScreenMap + (row << 6);
}
