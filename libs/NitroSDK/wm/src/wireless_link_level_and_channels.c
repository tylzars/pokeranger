#include "wireless_link_level_and_channels.h"
#include "wireless_library_init_and_messaging.h"
#include "cache_flush_and_invalidate.h"

u16 WM_GetAllowedChannel(void) {
    if (WMi_CheckInitialized() != 0) {
        return 0x8000;
    }
    return SYSTEM_WORK_PTR->mNvramUserInfo.mAllowedChannel;
}

u16 GetLinkLevel(void) {
    WMArm9Buf *work = GetSystemWork();
    u16 state;

    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(work->mStatusArea, 2);
    state = work->mStatusArea->mState;
    switch (state) {
        case 9:
            DC_InvalidateRange(&work->mStatusArea->mConnectedChildren, 2);
            if (work->mStatusArea->mConnectedChildren == 0) {
                return 0;
            }
        case 10:
        case 11:
            DC_InvalidateRange(&work->mStatusArea->mLinkLevel, 2);
            return work->mStatusArea->mLinkLevel;
        default:
            return 0;
    }
}
