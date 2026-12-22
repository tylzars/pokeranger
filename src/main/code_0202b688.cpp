#include "main/code_0202b688.h"
#include "main/code_020b20b0.h"

#pragma thumb off

void SetBgScreenMap(Unk0202ba08 *background, void *screenMap) {
    if (background->mScreenMap != NULL && (background->mFlags & BG_FLAG_EXTERNAL_SCREEN_MAP) == 0) {
        func_020b20b0(background->mScreenMap);
    }
    background->mFlags |= BG_FLAG_EXTERNAL_SCREEN_MAP;
    background->mScreenMap = screenMap;
}
