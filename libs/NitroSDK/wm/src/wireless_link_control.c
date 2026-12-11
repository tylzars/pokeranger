#include "wireless_link_control.h"

s32 WMi_CheckInitialized(void);

u16 WM_GetAllowedChannel(void) {
    if (WMi_CheckInitialized() != 0) {
        return 0x8000;
    }
    return SYSTEM_WORK_PTR->mNvramUserInfo.mAllowedChannel;
}
