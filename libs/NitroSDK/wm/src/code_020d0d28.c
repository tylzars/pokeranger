#include "code_020d0d28.h"

extern u16 wmInitialized;
void DC_InvalidateRange(void *startAddr, u32 nBytes);
extern WMArm9Buf *wm9buf;

s32 WMi_CheckInitialized(void) {
    if (wmInitialized != 0) {
        return 0;
    }
    return 3;
}

// Returns 3 when the library is not set up or the state is 0 or 1, otherwise 0.
s32 WMi_CheckIdle(void) {
    s32 result;

    result = WMi_CheckInitialized();
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(wm9buf->mStatusArea, 2);
    if (wm9buf->mStatusArea->mState <= 1) {
        return 3;
    }
    return 0;
}

s32 WMi_CheckStateEx(s32 paramNum, ...) {
    char *b;
    s32 c;
    s32 d;
    s32 e;
    c = WMi_CheckInitialized();
    if (c != 0) {
        return c;
    }
    DC_InvalidateRange(wm9buf->mStatusArea, 2);
    d = *((u16 *) wm9buf->mStatusArea);
    b = (char *) (((u32) (&paramNum) & ~3) + 4);
    c = 3;
    if (paramNum == 0) {
        goto done;
    }
    e = 0;
    do {
        if (*((s32 *) ((b += 4) - 4)) == d) {
            c = e;
        }
    } while (--paramNum != 0);
done:
    return c;
}
