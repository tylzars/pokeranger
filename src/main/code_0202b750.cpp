#include "main/code_0202b750.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"

#pragma thumb off

void SetupBgScreenMap(Bg *background) {
    u32 count;
    u32 setCount;
    BgScreenData *screen;

    if ((background->mFlags & BG_FLAG_EXTERNAL_SCREEN_MAP) == 0) {
        setCount = background->mScreenEntryCount;
        if (setCount != 0) {
            count = setCount;
        } else {
            screen = background->mDesc->mScreenMap;
            count = screen->mWidth * screen->mHeight;
        }
        if ((background->mFlags & BG_FLAG_ENTRY_COUNT_SET) == 0 && background->mScreenMap != NULL &&
            setCount != count) {
            FreeBlock(background->mScreenMap);
            background->mScreenMap = NULL;
        }
        if (background->mScreenMap == NULL) {
            background->mScreenMap = (u16 *) AllocBlock(count * 2);
        }
        background->mScreenEntryCount = count;
    }
}
