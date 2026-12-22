#include "main/code_0202b990.h"

#pragma thumb off

u8 *GetBgScreenRow(Unk0202b990 *background, s32 row) {
    return background->mScreenMap + (row << 6);
}

u8 *GetBgWideScreenRow(Unk0202b990 *background, s32 row) {
    return background->mScreenMap + (row << 7);
}
