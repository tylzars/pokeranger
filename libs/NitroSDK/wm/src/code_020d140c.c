#include "code_020d140c.h"
#include "code_020d0988.h"

s32 WMi_CheckInitialized(void);
void DC_InvalidateRange(void *startAddr, u32 nBytes);

u16 func_020d140c(void) {
    WMArm9Buf *a = func_020d0e48();
    u16 b;

    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(a->mStatusArea, 2);
    b = a->mStatusArea->mState;
    switch (b) {
        case 9:
            DC_InvalidateRange(&a->mStatusArea->mConnectedChildren, 2);
            if (a->mStatusArea->mConnectedChildren == 0) {
                return 0;
            }
        case 10:
        case 11:
            DC_InvalidateRange(&a->mStatusArea->mLinkLevel, 2);
            return a->mStatusArea->mLinkLevel;
        default:
            return 0;
    }
}
