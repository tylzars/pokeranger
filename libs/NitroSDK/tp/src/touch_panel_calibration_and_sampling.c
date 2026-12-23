#include "touch_panel_calibration_and_sampling.h"
#include "touch_panel_init_and_replies.h"
#include "interrupt_and_copy_declarations.h"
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

void SendTouchCommand3(u32 a, u32 data) {
    u32 enabled;
    s32 isSent;

    enabled = OS_DisableInterrupts();
    isSent = PXI_SendWordByFifo(6, data | 0x03000300, 0) >= 0 ? 1 : 0;
    if (isSent == 0) {
        OS_RestoreInterrupts(enabled);
        gTouchPanelState.mErrorFlags |= 8;
        if (gTouchPanelState.mCallback != 0) {
            gTouchPanelState.mCallback(3, 4, 0);
        }
    } else {
        gTouchPanelState.mBusyFlags |= 8;
        gTouchPanelState.mErrorFlags &= ~8;
        OS_RestoreInterrupts(enabled);
    }
}

u32 TP_GetLatestIndexInAuto(void) {
    return gTouchPanelState.mSampleIndex;
}

u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 rawX1, u16 rawY1, u16 dx1, u16 dy1, u16 rawX2, u16 rawY2,
                          u16 dx2, u16 dy2) {
    s32 rxWidth;
    s32 dxWidth;
    s32 ryWidth;
    u32 dyWidth;
    s32 value;
    OSIntrMode enabled;

    if (rawX1 >= 0x1000 || rawY1 >= 0x1000 || rawX2 >= 0x1000 || rawY2 >= 0x1000) {
        return 1;
    }
    if (dx1 >= 0x100 || dx2 >= 0x100 || dy1 >= 0xc0 || dy2 >= 0xc0) {
        return 1;
    }
    if (dx1 == dx2 || dy1 == dy2 || rawX1 == rawX2 || rawY1 == rawY2) {
        return 1;
    }
    enabled = OS_DisableInterrupts();
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = (rawX1 - rawX2) << 8;
    reg_CP_DIV_DENOM = (u32) (dx1 - dx2);
    ryWidth = rawY1 - rawY2;
    dyWidth = dy1 - dy2;
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    value = reg_CP_DIV_RESULT_L;
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = ryWidth << 8;
    reg_CP_DIV_DENOM = dyWidth;
    if (value >= 0x8000 || value < -0x8000) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    calibrate->mXDotSize = value;
    value = (s16) ((((rawX1 + rawX2) << 8) - calibrate->mXDotSize * (dx1 + dx2)) >> 7);
    if (value >= 0x8000 || value < -0x8000) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    calibrate->mX0 = value;
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    value = reg_CP_DIV_RESULT_L;
    OS_RestoreInterrupts(enabled);
    if (value >= 0x8000 || value < -0x8000) {
        return 1;
    }
    calibrate->mYDotSize = value;
    value = (s16) ((((rawY1 + rawY2) << 8) - calibrate->mYDotSize * (dy1 + dy2)) >> 7);
    if (value >= 0x8000 || value < -0x8000) {
        return 1;
    }
    calibrate->mY0 = value;
    return 0;
}

void TP_GetCalibratedPoint(TPData *disp, TPData *raw) {
    TouchCalibration *calibration;

    if (gTouchPanelState.mCalibrationSet == 0) {
        *disp = *raw;
        return;
    }
    calibration = &gTouchPanelState.mCalibration;
    disp->mTouch = raw->mTouch;
    disp->mValidity = raw->mValidity;
    if (raw->mTouch == 0) {
        disp->mX = 0;
        disp->mY = 0;
        return;
    }
    disp->mX = ((s64) ((u16) raw->mX << 2) - calibration->mX0) * calibration->mXDotSizeInverse >> 22;
    if (disp->mX < 0) {
        disp->mX = 0;
    } else if (disp->mX > 255) {
        disp->mX = 255;
    }
    disp->mY = ((s64) ((u16) raw->mY << 2) - calibration->mY0) * calibration->mYDotSizeInverse >> 22;
    if (disp->mY < 0) {
        disp->mY = 0;
    } else if (disp->mY > 191) {
        disp->mY = 191;
    }
}

void TP_WaitBusy(u32 commandFlgs) {
    do {
    } while (gTouchPanelState.mBusyFlags & commandFlgs);
}

u32 TP_CheckError(u32 commandFlgs) {
    return gTouchPanelState.mErrorFlags & commandFlgs;
}
