#include "wireless_library_init_and_messaging.h"
#include "real_time_clock_requests.h"
#include "reset_request_and_mac_address.h"
#include "blocking_message_queue.h"
#include "wireless_state_connection_and_data_requests.h"
#include "arm_fifo_messaging.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "processor_fifo_link_init.h"
#include "cache_flush_and_invalidate.h"
#include "terminate_by_endless_halt.h"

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
    u32 time[3];
    u32 tgid;

    if (tgid_bak == 0x10000) {
        RTC_Init();
        if (GetTime(time) == 0) {
            tgid_bak = (u16) (time[2] + (time[1] << 8));
        }
    }
    tgid = (u16) (tgid_bak + 1);
    tgid_bak = tgid;
    return tgid;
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

void DC_StoreRange(const void *startAddr, u32 nBytes);

s32 InitWirelessCore(WMArm9Buf *wmSysBuf, u16 dmaNo, u32 size) {
    s32 port;
    s32 slot;
    u8 *buffer;

    if (wmInitialized != 0) {
        return 3;
    }
    wmInitialized = 1;
    if (wmSysBuf == 0) {
        wmInitialized = 0;
        return 6;
    }
    if (dmaNo > 3) {
        wmInitialized = 0;
        return 6;
    }
    if (((u32) wmSysBuf & 0x1f) != 0) {
        wmInitialized = 0;
        return 6;
    }
    InitFifoLink();
    if (PXI_IsCallbackReady(10, 1) == 0) {
        wmInitialized = 0;
        return 4;
    }
    DC_InvalidateRange(wmSysBuf, size);
    MI_DmaFill32(dmaNo, wmSysBuf, 0, size);
    wm9buf = wmSysBuf;
    wmSysBuf->mWM7 = (u8 *) wmSysBuf + 0x200;
    wm9buf->mStatusArea = (WMStatus *) ((u8 *) wm9buf->mWM7 + 0x300);
    wm9buf->mRequestArea = (u8 *) wm9buf->mStatusArea + 0x800;
    wm9buf->mMessageArea = (WirelessMessage *) ((u8 *) wm9buf->mRequestArea + 0x100);
    WmClearFifoRecvFlag();
    wm9buf->mDmaNo = dmaNo;
    for (port = 0; port < 16; port++) {
        SetPortCallback(port, 0, 0);
    }
    InitMessageQueue(&gWirelessRequestQueue, gWirelessRequestSlots, 10);
    buffer = gWirelessRequestBuffers[0];
    for (slot = 0; slot < 10; slot++) {
        ((WirelessMessage *) buffer)->mCommand = 0x8000;
        DC_StoreRange(buffer, 2);
        SendMessage(&gWirelessRequestQueue, buffer, 1);
        buffer += 0x100;
    }
    PXI_SetFifoRecvCallback(10, (void (*)(u32 wmSysBuf, u32 dmaNo)) ReceiveWirelessFifo);
    return 0;
}

s32 WM_Finish(void) {
    s32 result;

    if (WMi_CheckInitialized() != 0) {
        return 3;
    }
    result = WMi_CheckStateEx(1, 0);
    if (result != 0) {
        return result;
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

s32 SendWirelessCommand(u32 id, u16 paramNum, ...) {
    WirelessRequestBlock *request;
    char *args;
    s32 sendResult;
    s32 paramIndex;

    if (ReceiveMessage(&gWirelessRequestQueue, (OSMessage *) &request, 0) == 0) {
        return 8;
    }
    DC_InvalidateRange(request, 2);
    if ((request->mId & 0x8000) == 0) {
        JamMessage(&gWirelessRequestQueue, request, 1);
        return 8;
    }
    if (paramNum == 0) {
        DC_StoreRange(wm9buf->mRequestArea, 0x100);
        DC_InvalidateRange(request, 0x100);
        MI_DmaCopy32(wm9buf->mDmaNo, wm9buf->mRequestArea, request, 0x100);
    }
    request->mId = id;
    args = (char *) (((u32) (&paramNum) & ~3) + 4);
    paramIndex = 0;
    if ((s32) paramNum > 0) {
        do {
            request->mParams[paramIndex] = *((u32 *) ((args += 4) - 4));
            paramIndex++;
        } while (paramIndex < paramNum);
    }
    DC_StoreRange(request, 0x100);
    sendResult = PXI_SendWordByFifo(10, (u32) request, 0);
    SendMessage(&gWirelessRequestQueue, request, 1);
    if (sendResult < 0) {
        return 8;
    }
    return 2;
}

WMArm9Buf *GetSystemWork(void) {
    return wm9buf;
}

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
    char *args;
    s32 result;
    s32 state;
    s32 success;
    result = WMi_CheckInitialized();
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(wm9buf->mStatusArea, 2);
    state = *((u16 *) wm9buf->mStatusArea);
    args = (char *) (((u32) (&paramNum) & ~3) + 4);
    result = 3;
    if (paramNum == 0) {
        goto done;
    }
    success = 0;
    do {
        if (*((s32 *) ((args += 4) - 4)) == state) {
            result = success;
        }
    } while (--paramNum != 0);
done:
    return result;
}

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void ReceiveWirelessFifo(u32 tag, WirelessMessage *message, s32 error) {
    void (*callback)(void *tag);
    u32 state;
    u32 aid;
    u32 i;
    u8 *peerBytes;
    u8 *ssid;
    vu16 j;
    u16 k;

    if (error != 0) {
        return;
    }
    DC_InvalidateRange(wm9buf->mMessageArea, 0x100);
    if (wm9buf->mScanOnlyFlag == 0) {
        DC_InvalidateRange(wm9buf->mStatusArea, 0x800);
    }
    if (message != wm9buf->mMessageArea) {
        DC_InvalidateRange(message, 0x100);
    }
    if (message->mCommand >= 0x29) {
        if (message->mCommand == 0x80) {
            if (message->mResultCode == 0x13) {
                OS_Terminate();
            }
            if (wm9buf->mIndicationCallback != 0) {
                wm9buf->mIndicationCallback(message);
            }
        } else if (message->mCommand == 0x82) {
            if (wm9buf->mPortCallbacks[message->mPort] != 0) {
                message->mArg = wm9buf->mPortCallbackArgs[message->mPort];
                DC_InvalidateRange(message->mRecvBuf, wm9buf->mStatusArea->mUnk_46);
                wm9buf->mPortCallbacks[message->mPort](message);
            }
        } else if (message->mCommand == 0x81) {
            message->mCommand = 0xf;
            if (message->mArg != 0) {
                ((void (*)(void *)) message->mArg)(message);
            }
        }
    } else {
        if (message->mCommand == 0xe) {
            if ((u16) (message->mState + 0xfff5) <= 1) {
                if (message->mResultCode == 0) {
                    DC_InvalidateRange(message->mRecvBuf, wm9buf->mStatusArea->mUnk_46);
                }
            }
        }
        if (message->mCommand == 2 && message->mResultCode == 0) {
            callback = wm9buf->mCommandCallbacks[message->mCommand];
            WM_Finish();
            if (callback == 0) {
                return;
            }
            callback(message);
            return;
        }
        if (wm9buf->mCommandCallbacks[message->mCommand] != 0) {
            wm9buf->mCommandCallbacks[message->mCommand](message);
            if (wmInitialized == 0) {
                return;
            }
        }
        if (message->mCommand == 8 || message->mCommand == 12) {
            if (message->mCommand == 8) {
                peerBytes = (u8 *) message + 10;
                ssid = (u8 *) message + 20;
                state = message->mReplyState;
                aid = message->mLength;
                i = 0;
            } else if (message->mCommand == 12) {
                aid = 0;
                state = message->mReplyState;
                i = message->mLength;
                ssid = (u8 *) aid;
                peerBytes = (u8 *) message + 10;
            }
            if (state == 7 || state == 9) {
                gWirelessPortEvent.mCommand = 0x82;
                gWirelessPortEvent.mResultCode = 0;
                gWirelessPortEvent.mState = state;
                gWirelessPortEvent.mRecvBuf = 0;
                gWirelessPortEvent.mData = 0;
                gWirelessPortEvent.mLength = 0;
                gWirelessPortEvent.mAid = aid;
                gWirelessPortEvent.mOwnIndex = i;
                gWirelessPortEvent.mSeqNo = 0xffff;
                MI_CpuCopy8(peerBytes, gWirelessPortEvent.mPeerBytes, 6);
                if (ssid != 0) {
                    MIi_CpuCopy16(ssid, gWirelessPortEvent.mSsid, 0x18);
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
    if (message == wm9buf->mMessageArea) {
        return;
    }
    message->mCommand |= 0x8000;
    DC_StoreRange(message, 0x100);
}

void WmClearFifoRecvFlag(void) {
    if ((SYSTEM_WORK_PTR->mWmCallbackControl & 1) != 0) {
        SYSTEM_WORK_PTR->mWmCallbackControl &= ~1;
    }
}
