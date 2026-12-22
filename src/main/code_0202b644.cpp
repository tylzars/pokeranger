#include "main/code_0202b644.h"
#include "main/code_0202bdc4.h"

#pragma thumb off

void QueueBgDescScreenMap(Unk0202ba08 *background, u32 bgNumber, s32 tileX, s32 tileY) {
    BgScreenData *screen = background->mDesc->mScreenMap;
    QueueBgScreenRect(background, bgNumber, tileX, tileY, screen->mEntries, screen->mWidth, screen->mHeight);
}
