#include "main/code_0202b688.h"
#include "main/code_020b20b0.h"

#pragma thumb off

void SetBgScreenMap(Bg *background, void *screenMap) {
    if (background->mScreenMap != NULL && (background->mFlags & BG_FLAG_EXTERNAL_SCREEN_MAP) == 0) {
        FreeBlock(background->mScreenMap);
    }
    background->mFlags |= BG_FLAG_EXTERNAL_SCREEN_MAP;
    background->mScreenMap = (u16 *) screenMap;
}
