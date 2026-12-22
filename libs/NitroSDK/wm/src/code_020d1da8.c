#include "code_020d1da8.h"
#include "code_020d14e0.h"

s32 SendWirelessCommand(u32 id, u16 paramNum, ...);
WMArm9Buf *GetSystemWork(void);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));
void DC_StoreRange(const void *startAddr, u32 nBytes);

s32 MeasureChannel(WirelessMessageCallback a, u16 b, u16 c, u16 d, u16 e) {
    WMArm9Buf *work;
    u16 *p;
    s32 r;

    work = GetSystemWork();
    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(30, (void (*)(void *)) a);
    p = (u16 *) work->mRequestArea;
    p[0] = 30;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    p[4] = e;
    r = SendWirelessCommand(30, 0);
    if (r == 0) {
        return 2;
    }
    return r;
}

s32 StartMPEx(WirelessMessageCallback a, void *b, s32 c, void *d, u16 e, u16 f, u16 g, u32 h, u32 i, u32 j, u32 k) {
    WMArm9Buf *work;
    s32 r;

    work = GetSystemWork();
    r = WMi_CheckStateEx(2, 7, 8);
    if (r != 0) {
        return r;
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
    r = SendWirelessCommand(14, 10, b, (u32) c >> 1, d, (u16) e, f, g, h, i, j, k);
    if (r == 0) {
        return 2;
    }
    return r;
}

s32 SetMPDataToPortEx(WirelessMessageCallback a, void *b, void *c, u16 d, u16 e, u16 f, u16 g) {
    WMArm9Buf *work;
    s32 r;
    s32 v7;
    u16 v6;
    u16 v5;
    WMStatus *s;

    v5 = 1;
    work = GetSystemWork();
    s = work->mStatusArea;
    r = WMi_CheckStateEx(2, 9, 10);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&s->mMpSendSize, 2);
    v6 = s->mMpSendSize;
    DC_InvalidateRange(&s->mUnk_184w, 2);
    v7 = s->mUnk_184w == 0;
    if (v7 == 1) {
        DC_InvalidateRange(&s->mUnk_17e, 2);
        v5 = s->mUnk_17e;
        DC_InvalidateRange(&s->mMpReadyBitmap, 2);
    }
    if (c == 0) {
        return 6;
    }
    if (v5 == 0) {
        return 7;
    }
    DC_InvalidateRange(&s->mUnk_50, 2);
    if ((u32) c == s->mUnk_50) {
        return 6;
    }
    if (d + (v7 != 0 ? 4 : 2) > v6) {
        return 6;
    }
    if (d == 0) {
        return 6;
    }
    DC_StoreRange(c, d);
    r = SendWirelessCommand(15, 7, c, d, e, f, g, a, b);
    if (r == 0) {
        return 2;
    }
    return r;
}
