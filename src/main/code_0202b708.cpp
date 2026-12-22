#include "main/code_0202b708.h"
#include "main/code_0202b89c.h"
#include "main/code_0202b7d4.h"
#include "main/code_0202b750.h"
#include "main/code_0202b9a8.h"

#pragma thumb off

// Stores a description, sets up the blocks again and queues it, the screen at tile x, y.
void SetupBg(Unk0202ba08 *background, BgDesc *desc, u32 bgNumber, s32 tileX, s32 tileY) {
    background->mDesc = desc;
    background->mBgNumber = bgNumber;
    SetupBgChars(background, bgNumber);
    SetupBgPalette(background);
    SetupBgScreenMap(background);
    QueueBgDesc(background, bgNumber, tileX, tileY);
}
