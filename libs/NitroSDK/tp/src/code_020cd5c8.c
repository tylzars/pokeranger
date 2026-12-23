#include "code_020cd5c8.h"
#include "code_020cd8d0.h"
#include "callees_020ca000.h"
#include "arm_fifo_messaging.h"

void TP_SetCalibrateParam(TPCalibrateParam *param) {
    OSIntrMode enabled;
    s32 xDotSize;
    s32 yDotSize;

    if (param == 0) {
        gTouchPanelState.mCalibrationSet = 0;
        return;
    }
    enabled = OS_DisableInterrupts();
    xDotSize = param->mXDotSize;
    if (xDotSize != 0) {
        reg_CP_DIVCNT = 0;
        reg_CP_DIV_NUMER_L = 0x10000000;
        reg_CP_DIV_DENOM = (u32) xDotSize;
        gTouchPanelState.mCalibration.mX0 = param->mX0;
        gTouchPanelState.mCalibration.mXDotSize = param->mXDotSize;
        while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
        }
        gTouchPanelState.mCalibration.mXDotSizeInverse = reg_CP_DIV_RESULT_L;
    } else {
        gTouchPanelState.mCalibration.mX0 = 0;
        gTouchPanelState.mCalibration.mXDotSize = 0;
        gTouchPanelState.mCalibration.mXDotSizeInverse = 0;
    }
    yDotSize = param->mYDotSize;
    if (yDotSize != 0) {
        reg_CP_DIVCNT = 0;
        reg_CP_DIV_NUMER_L = 0x10000000;
        reg_CP_DIV_DENOM = (u32) yDotSize;
        gTouchPanelState.mCalibration.mY0 = param->mY0;
        gTouchPanelState.mCalibration.mYDotSize = param->mYDotSize;
        while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
        }
        gTouchPanelState.mCalibration.mYDotSizeInverse = reg_CP_DIV_RESULT_L;
    } else {
        gTouchPanelState.mCalibration.mY0 = 0;
        gTouchPanelState.mCalibration.mYDotSize = 0;
        gTouchPanelState.mCalibration.mYDotSizeInverse = 0;
    }
    OS_RestoreInterrupts(enabled);
    gTouchPanelState.mCalibrationSet = 1;
}

void TP_RequestAutoSamplingStartAsync(u32 vcount, u16 frequence, TPData *samplingBufs, u32 bufSize) {
    OSIntrMode enabled;
    u32 isSent;
    u32 index;

    gTouchPanelState.mSamplingBuffer = samplingBufs;
    gTouchPanelState.mSampleIndex = 0;
    gTouchPanelState.mFrequence = frequence;
    gTouchPanelState.mBufferSize = bufSize;
    for (index = 0; index < bufSize; index++) {
        gTouchPanelState.mSamplingBuffer[index].mTouch = 0;
    }
    enabled = OS_DisableInterrupts();
    if (PXI_SendWordByFifo(6, (frequence & 0xff) | 0x02000100, 0) < 0) {
        isSent = 0;
    } else {
        if (PXI_SendWordByFifo(6, vcount | 0x01010000, 0) < 0) {
            isSent = 0;
        } else {
            isSent = 1;
        }
    }
    if ((u8) isSent == 0) {
        OS_RestoreInterrupts(enabled);
        gTouchPanelState.mErrorFlags |= 2;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(1, 4, 0);
        }
    } else {
        gTouchPanelState.mBusyFlags |= 2;
        gTouchPanelState.mErrorFlags &= ~2;
        OS_RestoreInterrupts(enabled);
    }
}
