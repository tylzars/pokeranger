#include "code_020d0988.h"
#include "code_020cf220.h"
#include "code_020c8100.h"
#include "code_020c6ad0.h"
#include "code_020d14e0.h"
#include "wireless_system_commands.h"
#include "code_020ca19c.h"
#include "code_020c833c.h"
#include "code_020cf470.h"
#include "code_020c9fb8.h"
#include "arm_fifo_messaging.h"

static u32 tgid_bak = 0x10000;
static u16 wmInitialized;
static WMArm9Buf *wm9buf;
static OSMessageQueue gWirelessRequestQueue;
static OSMessage gWirelessRequestSlots[10];
static PortRecvCallback gWirelessPortEvent;
static u8 gWirelessRequestBuffers[10][0x100] __attribute__((aligned(32)));

u16 WM_GetDispersionBeaconPeriod(void) {
    u8 address[6];
    s32 index;
    u16 sum;

    OS_GetMacAddress(address);
    for (index = 0, sum = 0; index < 6; index++) {
        sum = sum + address[index];
    }
    sum = sum + SYSTEM_WORK_PTR->mVblankCount;
    sum = sum * 7;
    return sum % 20 + 200;
}

u16 WM_GetDispersionScanPeriod(void) {
    u8 address[6];
    s32 index;
    u16 sum;

    OS_GetMacAddress(address);
    for (index = 0, sum = 0; index < 6; index++) {
        sum = sum + address[index];
    }
    sum = sum + SYSTEM_WORK_PTR->mVblankCount;
    sum = sum * 13;
    return sum % 10 + 30;
}

u16 WM_GetNextTgid(void) {
    u32 b[3];
    u32 c;

    if (tgid_bak == 0x10000) {
        RTC_Init();
        if (GetTime(b) == 0) {
            tgid_bak = (u16) (b[2] + (b[1] << 8));
        }
    }
    c = (u16) (tgid_bak + 1);
    tgid_bak = c;
    return c;
}

// Sets up the system buffer for the DMA channel dmaNo and clears WMArm9Buf.mScanOnlyFlag.
s32 WM_Init(void *wmSysBuf, u16 dmaNo) {
    s32 result;

    result = InitWirelessCore(wmSysBuf, dmaNo, 0xf00);
    if (result == 0) {
        wm9buf->mScanOnlyFlag = 0;
    }
    return result;
}

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);

s32 InitWirelessCore(WMArm9Buf *a, u16 b, u32 c) {
    s32 d;
    s32 e;
    u8 *f;

    if (wmInitialized != 0) {
        return 3;
    }
    wmInitialized = 1;
    if (a == 0) {
        wmInitialized = 0;
        return 6;
    }
    if (b > 3) {
        wmInitialized = 0;
        return 6;
    }
    if (((u32) a & 0x1f) != 0) {
        wmInitialized = 0;
        return 6;
    }
    InitFifoLink();
    if (PXI_IsCallbackReady(10, 1) == 0) {
        wmInitialized = 0;
        return 4;
    }
    DC_InvalidateRange(a, c);
    MI_DmaFill32(b, a, 0, c);
    wm9buf = a;
    a->mWM7 = (u8 *) a + 0x200;
    wm9buf->mStatusArea = (WMStatus *) ((u8 *) wm9buf->mWM7 + 0x300);
    wm9buf->mRequestArea = (u8 *) wm9buf->mStatusArea + 0x800;
    wm9buf->mMessageArea = (WirelessMessage *) ((u8 *) wm9buf->mRequestArea + 0x100);
    WmClearFifoRecvFlag();
    wm9buf->mDmaNo = b;
    for (d = 0; d < 16; d++) {
        SetPortCallback(d, 0, 0);
    }
    InitMessageQueue(&gWirelessRequestQueue, gWirelessRequestSlots, 10);
    f = gWirelessRequestBuffers[0];
    for (e = 0; e < 10; e++) {
        ((WirelessMessage *) f)->mCommand = 0x8000;
        DC_StoreRange(f, 2);
        SendMessage(&gWirelessRequestQueue, f, 1);
        f += 0x100;
    }
    PXI_SetFifoRecvCallback(10, (void (*)(u32 a, u32 b)) ReceiveWirelessFifo);
    return 0;
}

s32 WMi_CheckInitialized(void);
s32 WMi_CheckStateEx(s32 paramNum, ...);

s32 WM_Finish(void) {
    s32 r;

    if (WMi_CheckInitialized() != 0) {
        return 3;
    }
    r = WMi_CheckStateEx(1, 0);
    if (r != 0) {
        return r;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(10, (void (*)(u32 a, u32 b)) NULL);
    wm9buf = NULL;
    wmInitialized = 0;
    return 0;
}

void WMi_SetCallbackTable(u32 id, void (*callback)(void *)) {
    wm9buf->mCommandCallbacks[id] = callback;
}

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);

s32 SendWirelessCommand(u32 id, u16 paramNum, ...) {
    WirelessRequestBlock *e;
    char *b;
    s32 c;
    s32 d;

    if (ReceiveMessage(&gWirelessRequestQueue, (OSMessage *) &e, 0) == 0) {
        return 8;
    }
    DC_InvalidateRange(e, 2);
    if ((e->mId & 0x8000) == 0) {
        JamMessage(&gWirelessRequestQueue, e, 1);
        return 8;
    }
    if (paramNum == 0) {
        DC_StoreRange(wm9buf->mRequestArea, 0x100);
        DC_InvalidateRange(e, 0x100);
        MI_DmaCopy32(wm9buf->mDmaNo, wm9buf->mRequestArea, e, 0x100);
    }
    e->mId = id;
    b = (char *) (((u32) (&paramNum) & ~3) + 4);
    d = 0;
    if ((s32) paramNum > 0) {
        do {
            e->mParams[d] = *((u32 *) ((b += 4) - 4));
            d++;
        } while (d < paramNum);
    }
    DC_StoreRange(e, 0x100);
    c = PXI_SendWordByFifo(10, (u32) e, 0);
    SendMessage(&gWirelessRequestQueue, e, 1);
    if (c < 0) {
        return 8;
    }
    return 2;
}

WMArm9Buf *GetSystemWork(void) {
    return wm9buf;
}

void DC_InvalidateRange(void *startAddr, u32 nBytes);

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

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void OS_Terminate(void);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void ReceiveWirelessFifo(u32 a, WirelessMessage *b, s32 c) {
    void (*d)(void *a);
    u32 g;
    u32 h;
    u32 i;
    u8 *e;
    u8 *f;
    vu16 j;
    u16 k;

    if (c != 0) {
        return;
    }
    DC_InvalidateRange(wm9buf->mMessageArea, 0x100);
    if (wm9buf->mScanOnlyFlag == 0) {
        DC_InvalidateRange(wm9buf->mStatusArea, 0x800);
    }
    if (b != wm9buf->mMessageArea) {
        DC_InvalidateRange(b, 0x100);
    }
    if (b->mCommand >= 0x29) {
        if (b->mCommand == 0x80) {
            if (b->mResultCode == 0x13) {
                OS_Terminate();
            }
            if (wm9buf->mIndicationCallback != 0) {
                wm9buf->mIndicationCallback(b);
            }
        } else if (b->mCommand == 0x82) {
            if (wm9buf->mPortCallbacks[b->mPort] != 0) {
                b->mArg = wm9buf->mPortCallbackArgs[b->mPort];
                DC_InvalidateRange(b->mRecvBuf, wm9buf->mStatusArea->mUnk_46);
                wm9buf->mPortCallbacks[b->mPort](b);
            }
        } else if (b->mCommand == 0x81) {
            b->mCommand = 0xf;
            if (b->mArg != 0) {
                ((void (*)(void *)) b->mArg)(b);
            }
        }
    } else {
        if (b->mCommand == 0xe) {
            if ((u16) (b->mState + 0xfff5) <= 1) {
                if (b->mResultCode == 0) {
                    DC_InvalidateRange(b->mRecvBuf, wm9buf->mStatusArea->mUnk_46);
                }
            }
        }
        if (b->mCommand == 2 && b->mResultCode == 0) {
            d = wm9buf->mCommandCallbacks[b->mCommand];
            WM_Finish();
            if (d == 0) {
                return;
            }
            d(b);
            return;
        }
        if (wm9buf->mCommandCallbacks[b->mCommand] != 0) {
            wm9buf->mCommandCallbacks[b->mCommand](b);
            if (wmInitialized == 0) {
                return;
            }
        }
        if (b->mCommand == 8 || b->mCommand == 12) {
            if (b->mCommand == 8) {
                e = (u8 *) b + 10;
                f = (u8 *) b + 20;
                g = b->mReplyState;
                h = b->mLength;
                i = 0;
            } else if (b->mCommand == 12) {
                h = 0;
                g = b->mReplyState;
                i = b->mLength;
                f = (u8 *) h;
                e = (u8 *) b + 10;
            }
            if (g == 7 || g == 9) {
                gWirelessPortEvent.mCommand = 0x82;
                gWirelessPortEvent.mResultCode = 0;
                gWirelessPortEvent.mState = g;
                gWirelessPortEvent.mRecvBuf = 0;
                gWirelessPortEvent.mData = 0;
                gWirelessPortEvent.mLength = 0;
                gWirelessPortEvent.mAid = h;
                gWirelessPortEvent.mOwnIndex = i;
                gWirelessPortEvent.mSeqNo = 0xffff;
                MI_CpuCopy8(e, gWirelessPortEvent.mPeerBytes, 6);
                if (f != 0) {
                    MIi_CpuCopy16(f, gWirelessPortEvent.mSsid, 0x18);
                } else {
                    j = 0;
                    MIi_CpuClear16(j, gWirelessPortEvent.mSsid, 0x18);
                }
                for (k = 0; k < 16; k++) {
                    gWirelessPortEvent.mPort = k;
                    if (wm9buf->mPortCallbacks[k] != 0) {
                        gWirelessPortEvent.mArg = wm9buf->mPortCallbackArgs[k];
                        wm9buf->mPortCallbacks[k](&gWirelessPortEvent);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(wm9buf->mMessageArea, 0x100);
    WmClearFifoRecvFlag();
    if (b == wm9buf->mMessageArea) {
        return;
    }
    b->mCommand |= 0x8000;
    DC_StoreRange(b, 0x100);
}
