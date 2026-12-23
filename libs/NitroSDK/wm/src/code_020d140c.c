#include "code_020d140c.h"
#include "code_020d0988.h"
#include "code_020c6fb0.h"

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
