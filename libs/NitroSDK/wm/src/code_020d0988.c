#include "code_020d0988.h"
#include "code_020c833c.h"
#include "wireless_system_commands.h"
#include "wireless_init_and_command_send.h"

extern WMArm9Buf *wm9buf;
extern WirelessMessage data_020f930c;

void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void func_020c80ec(void);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void func_020d0988(u32 a, WirelessMessage *b, s32 c) {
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
                func_020c80ec();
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
                data_020f930c.mCommand = 0x82;
                data_020f930c.mResultCode = 0;
                data_020f930c.mState = g;
                data_020f930c.mRecvBuf = 0;
                data_020f930c.mData = 0;
                data_020f930c.mLength = 0;
                data_020f930c.mAid = h;
                data_020f930c.mOwnIndex = i;
                data_020f930c.mSeqNo = 0xffff;
                MI_CpuCopy8(e, data_020f930c.mPeerBytes, 6);
                if (f != 0) {
                    MIi_CpuCopy16(f, data_020f930c.mSsid, 0x18);
                } else {
                    j = 0;
                    MIi_CpuClear16(j, data_020f930c.mSsid, 0x18);
                }
                for (k = 0; k < 16; k++) {
                    data_020f930c.mPort = k;
                    if (wm9buf->mPortCallbacks[k] != 0) {
                        data_020f930c.mArg = wm9buf->mPortCallbackArgs[k];
                        wm9buf->mPortCallbacks[k](&data_020f930c);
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
