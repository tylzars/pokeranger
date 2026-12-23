#include "code_020d1da8.h"
#include "code_020d14e0.h"
#include "code_020d0988.h"
#include "code_020c6fb0.h"

void DC_StoreRange(const void *startAddr, u32 nBytes);

s32 MeasureChannel(WirelessMessageCallback a, u16 b, u16 c, u16 d, u16 e) {
    WMArm9Buf *work;
    u16 *request;
    s32 result;

    work = GetSystemWork();
    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(30, (void (*)(void *)) a);
    request = (u16 *) work->mRequestArea;
    request[0] = 30;
    request[1] = b;
    request[2] = c;
    request[3] = d;
    request[4] = e;
    result = SendWirelessCommand(30, 0);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 StartMPEx(WirelessMessageCallback a, void *b, s32 c, void *d, u16 e, u16 f, u16 g, u32 h, u32 i, u32 j, u32 k) {
    WMArm9Buf *work;
    s32 result;

    work = GetSystemWork();
    result = WMi_CheckStateEx(2, 7, 8);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&work->mStatusArea->mUnk_184w, 2);
    DC_InvalidateRange(&work->mStatusArea->mUnk_c2, 2);
    if (work->mStatusArea->mUnk_184w != 0) {
        if (work->mStatusArea->mUnk_c2 != 1) {
            return 3;
        }
    }
    DC_InvalidateRange(&work->mStatusArea->mMpFlag, 4);
    if (work->mStatusArea->mMpFlag == 1) {
        return 3;
    }
    if (c < GetMPReceiveBufferSize()) {
        return 6;
    }
    if (c & 0x3f) {
        return 6;
    }
    if (e < GetMPSendBufferSize()) {
        return 6;
    }
    if ((e & 0x1f) != 0) {
        return 6;
    }
    WMi_SetCallbackTable(14, (void (*)(void *)) a);
    result = SendWirelessCommand(14, 10, b, (u32) c >> 1, d, (u16) e, f, g, h, i, j, k);
    if (result == 0) {
        return 2;
    }
    return result;
}

s32 SetMPDataToPortEx(WirelessMessageCallback a, void *b, void *c, u16 d, u16 e, u16 f, u16 g) {
    WMArm9Buf *work;
    s32 result;
    s32 v7;
    u16 v6;
    u16 v5;
    WMStatus *status;

    v5 = 1;
    work = GetSystemWork();
    status = work->mStatusArea;
    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&status->mMpSendSize, 2);
    v6 = status->mMpSendSize;
    DC_InvalidateRange(&status->mUnk_184w, 2);
    v7 = status->mUnk_184w == 0;
    if (v7 == 1) {
        DC_InvalidateRange(&status->mUnk_17e, 2);
        v5 = status->mUnk_17e;
        DC_InvalidateRange(&status->mMpReadyBitmap, 2);
    }
    if (c == 0) {
        return 6;
    }
    if (v5 == 0) {
        return 7;
    }
    DC_InvalidateRange(&status->mUnk_50, 2);
    if ((u32) c == status->mUnk_50) {
        return 6;
    }
    if (d + (v7 != 0 ? 4 : 2) > v6) {
        return 6;
    }
    if (d == 0) {
        return 6;
    }
    DC_StoreRange(c, d);
    result = SendWirelessCommand(15, 7, c, d, e, f, g, a, b);
    if (result == 0) {
        return 2;
    }
    return result;
}
