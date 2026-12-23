#include "touch_panel_init_and_replies.h"
#include "arm_fifo_messaging.h"
#include "touch_panel_calibration_and_sampling.h"
#include "terminate_by_endless_halt.h"
#include "processor_fifo_link_init.h"
#include "console_type_detection.h"

static u16 gTouchPanelInitialized;

TouchPanelSamplingState gTouchPanelState;

void TPi_TpCallback(u32 tag, u32 data, u32 err) {
    u32 command;
    u32 result;
    u16 halfData;
    SPITpData touchData;
    SPITpData bufferedData;
    TPData *i;

    halfData = data;
    command = (u32) ((halfData & 0x7f00) << 8) >> 16;
    if (err != 0) {
        gTouchPanelState.mErrorFlags |= 1 << command;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(command, 4, 0);
        }
        return;
    }
    if (command == 0x10) {
        gTouchPanelState.mSampleIndex++;
        if (gTouchPanelState.mSampleIndex >= gTouchPanelState.mBufferSize) {
            gTouchPanelState.mSampleIndex = 0;
        }
        touchData.halfs[0] = SYSTEM_WORK_PTR->mTouchPanel[0];
        i = &gTouchPanelState.mSamplingBuffer[gTouchPanelState.mSampleIndex];
        touchData.halfs[1] = SYSTEM_WORK_PTR->mTouchPanel[1];
        i->mX = touchData.e.mX;
        i->mY = touchData.e.mY;
        i->mTouch = (u8) touchData.e.mTouch;
        i->mValidity = (u8) touchData.e.mValidity;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(command, 0, (u8) gTouchPanelState.mSampleIndex);
        }
        return;
    }
    if ((data & 0x1000000) == 0) {
        return;
    }
    switch (halfData & 0xff) {
        case 0:
            switch (command) {
                case 0:
                    bufferedData.halfs[0] = SYSTEM_WORK_PTR->mTouchPanel[0];
                    bufferedData.halfs[1] = SYSTEM_WORK_PTR->mTouchPanel[1];
                    gTouchPanelState.mUnk_32 = 0;
                    gTouchPanelState.mX = bufferedData.e.mX;
                    gTouchPanelState.mY = bufferedData.e.mY;
                    gTouchPanelState.mTouch = (u8) bufferedData.e.mTouch;
                    gTouchPanelState.mValidity = (u8) bufferedData.e.mValidity;
                    break;
                case 1:
                    gTouchPanelState.mUnk_32 = 2;
                    break;
                case 2:
                    gTouchPanelState.mUnk_32 = 0;
                    break;
            }
            gTouchPanelState.mBusyFlags &= ~(1 << command);
            if (gTouchPanelState.mCallback != 0) {
                gTouchPanelState.mCallback(command, 0, 0);
            }
            break;
        case 4:
            result = 3;
            goto L1;
        case 2:
            result = 1;
            goto L1;
        case 3:
            result = 2;
        L1:
            gTouchPanelState.mErrorFlags |= 1 << command;
            gTouchPanelState.mBusyFlags &= ~(1 << command);
            if (gTouchPanelState.mCallback != 0) {
                gTouchPanelState.mCallback(command, (u8) result, 0);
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
