#include "code_020cd8d0.h"
#include "code_020ca19c.h"
#include "touch_panel_sampling.h"
#include "code_020c80ec.h"
#include "code_020c9fb8.h"

static u16 gTouchPanelInitialized;

TouchPanelSamplingState gTouchPanelState;

void TPi_TpCallback(u32 tag, u32 data, u32 err) {
    u32 f;
    u32 g;
    u16 h;
    Unk020cd8d0 d;
    Unk020cd8d0 e;
    TPData *i;

    h = data;
    f = (u32) ((h & 0x7f00) << 8) >> 16;
    if (err != 0) {
        gTouchPanelState.mErrorFlags |= 1 << f;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(f, 4, 0);
        }
        return;
    }
    if (f == 0x10) {
        gTouchPanelState.mSampleIndex++;
        if (gTouchPanelState.mSampleIndex >= gTouchPanelState.mBufferSize) {
            gTouchPanelState.mSampleIndex = 0;
        }
        d.mUnk_00 = *(u16 *) 0x027fffaa;
        i = &gTouchPanelState.mSamplingBuffer[gTouchPanelState.mSampleIndex];
        d.mUnk_02 = *(u16 *) 0x027fffac;
        i->mX = d.mUnk_00_0;
        i->mY = d.mUnk_00_12;
        i->mTouch = (u8) d.mUnk_00_24;
        i->mValidity = (u8) d.mUnk_00_25;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(f, 0, (u8) gTouchPanelState.mSampleIndex);
        }
        return;
    }
    if ((data & 0x1000000) == 0) {
        return;
    }
    switch (h & 0xff) {
        case 0:
            switch (f) {
            case 0:
                e.mUnk_00 = *(u16 *) 0x027fffaa;
                e.mUnk_02 = *(u16 *) 0x027fffac;
                gTouchPanelState.mUnk_32 = 0;
                gTouchPanelState.mX = e.mUnk_00_0;
                gTouchPanelState.mY = e.mUnk_00_12;
                gTouchPanelState.mTouch = (u8) e.mUnk_00_24;
                gTouchPanelState.mValidity = (u8) e.mUnk_00_25;
                break;
            case 1:
                gTouchPanelState.mUnk_32 = 2;
                break;
            case 2:
                gTouchPanelState.mUnk_32 = 0;
                break;
            }
            gTouchPanelState.mBusyFlags &= ~(1 << f);
            if (gTouchPanelState.mCallback != 0) {
                gTouchPanelState.mCallback(f, 0, 0);
            }
            break;
        case 4:
            g = 3;
            goto L1;
        case 2:
            g = 1;
            goto L1;
        case 3:
            g = 2;
        L1:
            gTouchPanelState.mErrorFlags |= 1 << f;
            gTouchPanelState.mBusyFlags &= ~(1 << f);
            if (gTouchPanelState.mCallback != 0) {
                gTouchPanelState.mCallback(f, (u8) g, 0);
            }
            break;
        default:
            OS_Terminate();
            break;
    }
}

void TP_Init(void) {
    if (gTouchPanelInitialized != 0) {
        return;
    }
    gTouchPanelInitialized = 1;
    InitFifoLink();
    gTouchPanelState.mUnk_32 = 0;
    gTouchPanelState.mBusyFlags = 0;
    gTouchPanelState.mSampleIndex = 0;
    gTouchPanelState.mCallback = 0;
    gTouchPanelState.mSamplingBuffer = 0;
    gTouchPanelState.mCalibrationSet = 0;
    gTouchPanelState.mErrorFlags = 0;
    while (PXI_IsCallbackReady(6, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(6, (void (*)(u32 a, u32 b))TPi_TpCallback);
}
