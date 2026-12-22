#include "code_020cd5c8.h"
#include "code_020cd8d0.h"

u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);

void TP_SetCalibrateParam(TPCalibrateParam *param) {
    OSIntrMode b;
    s32 c;
    s32 d;

    if (param == 0) {
        gTouchPanelState.mCalibrationSet = 0;
        return;
    }
    b = OS_DisableInterrupts();
    c = param->mXDotSize;
    if (c != 0) {
        reg_CP_DIVCNT = 0;
        reg_CP_DIV_NUMER_L = 0x10000000;
        reg_CP_DIV_DENOM = (u32) c;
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
    d = param->mYDotSize;
    if (d != 0) {
        reg_CP_DIVCNT = 0;
        reg_CP_DIV_NUMER_L = 0x10000000;
        reg_CP_DIV_DENOM = (u32) d;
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
    OS_RestoreInterrupts(b);
    gTouchPanelState.mCalibrationSet = 1;
}

void TP_RequestAutoSamplingStartAsync(u32 vcount, u32 frequence, TPData *samplingBufs, u32 bufSize) {
    OSIntrMode e;
    u32 f;
    u32 g;

    gTouchPanelState.mSamplingBuffer = samplingBufs;
    gTouchPanelState.mSampleIndex = 0;
    gTouchPanelState.mFrequence = frequence;
    gTouchPanelState.mBufferSize = bufSize;
    for (g = 0; g < bufSize; g++) {
        gTouchPanelState.mSamplingBuffer[g].mTouch = 0;
    }
    e = OS_DisableInterrupts();
    if (PXI_SendWordByFifo(6, (frequence & 0xff) | 0x02000100, 0) < 0) {
        f = 0;
    } else {
        if (PXI_SendWordByFifo(6, vcount | 0x01010000, 0) < 0) {
            f = 0;
        } else {
            f = 1;
        }
    }
    if ((u8) f == 0) {
        OS_RestoreInterrupts(e);
        gTouchPanelState.mErrorFlags |= 2;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(1, 4, 0);
        }
    } else {
        gTouchPanelState.mBusyFlags |= 2;
        gTouchPanelState.mErrorFlags &= ~2;
        OS_RestoreInterrupts(e);
    }
}
