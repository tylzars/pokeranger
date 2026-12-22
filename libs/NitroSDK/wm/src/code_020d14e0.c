#include "code_020d14e0.h"
#include "code_020d0988.h"

s32 WMi_CheckStateEx(s32 paramNum, ...);
s32 WMi_CheckInitialized(void);
void WMi_SetCallbackTable(u32 id, void (*callback)(void *));
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void MI_CpuFill8(void *dstp, u32 b, u32 c);

s32 func_020d1794(WirelessMessageCallback a, void *b, void *d, s32 e, u16 f) {
    u16 *c = b;
    Unk020d1794 *g;
    s32 h = WMi_CheckStateEx(1, 2);

    if (h != 0) {
        return h;
    }
    if (c == 0) {
        return 6;
    }
    DC_StoreRange(c, *c << 1);
    WMi_SetCallbackTable(12, (void (*)(void *)) a);
    g = GetSystemWork()->mRequestArea;
    g->mUnk_00 = 12;
    g->mUnk_04 = c;
    if (d != 0) {
        MI_CpuCopy8(d, g->mUnk_08, 0x18);
    } else {
        MI_CpuFill8(g->mUnk_08, 0, 0x18);
    }
    g->mUnk_20 = e;
    g->mUnk_26 = f;
    h = SendWirelessCommand(12, 0);
    if (h == 0) {
        return 2;
    }
    return h;
}

s32 func_020d16f8(WirelessMessageCallback a, u16 c) {
    WMArm9Buf *b = GetSystemWork();
    s32 d = WMi_CheckStateEx(2, 7, 9);

    if (d != 0) {
        return d;
    }
    DC_InvalidateRange(&b->mStatusArea->mConnectedChildren, 2);
    if ((b->mStatusArea->mConnectedChildren & c & 0xfffe) == 0) {
        return 7;
    }
    WMi_SetCallbackTable(13, (void (*)(void *)) a);
    d = SendWirelessCommand(13, 1, c);
    if (d == 0) {
        return 2;
    }
    return d;
}

s32 func_020d16ac(WirelessMessageCallback a) {
    u32 b = OS_DisableInterrupts();
    s32 c = WMi_CheckInitialized();

    if (c != 0) {
        OS_RestoreInterrupts(b);
        return c;
    }
    GetSystemWork()->mIndicationCallback = (void (*)(void *)) a;
    OS_RestoreInterrupts(b);
    return 0;
}

s32 func_020d1650(u16 a, WirelessMessageCallback b, void *c) {
    u32 d = OS_DisableInterrupts();
    s32 e = WMi_CheckInitialized();
    WMArm9Buf *f;

    if (e != 0) {
        OS_RestoreInterrupts(d);
        return e;
    }
    f = GetSystemWork();
    f->mPortCallbacks[a] = (WirelessPortCallback) b;
    f->mPortCallbackArgs[a] = c;
    OS_RestoreInterrupts(d);
    return 0;
}

s32 func_020d15cc(void) {
    WMArm9Buf *a = GetSystemWork();

    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&a->mStatusArea->mMpFlag, 4);
    if (a->mStatusArea->mMpFlag == 1) {
        return 0;
    }
    DC_InvalidateRange(&a->mStatusArea->mUnk_18e, 4);
    return (a->mStatusArea->mUnk_18e + 0x1f) & ~0x1f;
}

s32 func_020d14e0(void) {
    WMArm9Buf *a = GetSystemWork();
    u32 b;
    u32 c;

    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&a->mStatusArea->mMpFlag, 4);
    if (a->mStatusArea->mMpFlag == 1) {
        return 0;
    }
    DC_InvalidateRange(&a->mStatusArea->mOwnMemberIndex, 2);
    b = a->mStatusArea->mOwnMemberIndex == 0;
    DC_InvalidateRange(&a->mStatusArea->mUnk_190, 2);
    c = a->mStatusArea->mUnk_190;
    if (b != 1) {
        return ((c + 0x51) & ~0x1f) << 1;
    }
    DC_InvalidateRange(&a->mStatusArea->mMaxEntry, 2);
    return (((c + 12) * a->mStatusArea->mMaxEntry + 0x29) & ~0x1f) << 1;
}
