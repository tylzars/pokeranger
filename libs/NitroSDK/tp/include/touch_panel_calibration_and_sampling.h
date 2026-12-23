#pragma once

#include "types.h"
#include "registers.h"
#include "archive_register_load_and_command_queue.h"

typedef struct TPData {
    /* 00 */ s16 mX;
    /* 02 */ s16 mY;
    /* 04 */ u16 mTouch;
    /* 06 */ u16 mValidity;
} TPData;

typedef struct TouchCalibration {
    /* 00 */ s32 mX0;
    /* 04 */ s32 mXDotSize;
    /* 08 */ s32 mXDotSizeInverse;
    /* 0c */ s32 mY0;
    /* 10 */ s32 mYDotSize;
    /* 14 */ s32 mYDotSizeInverse;
} TouchCalibration;

typedef struct TouchPanelSamplingState {
    /* 00 */ void (*mCallback)(u32, u32, u32);
    /* 04 */ u16 mX;
    /* 06 */ u16 mY;
    /* 08 */ u16 mTouch;
    /* 0a */ u16 mValidity;
    /* 0c */ u16 mSampleIndex;
    /* 0e */ u16 mFrequence;
    /* 10 */ TPData *mSamplingBuffer;
    /* 14 */ u16 mBufferSize;
    /* 16 */ u8 mUnk_16[2];
    /* 18 */ TouchCalibration mCalibration;
    /* 30 */ u16 mCalibrationSet;
    /* 32 */ vu16 mUnk_32;
    /* 34 */ vu16 mErrorFlags;
    /* 36 */ vu16 mBusyFlags;
} TouchPanelSamplingState;

typedef struct TPCalibrateParam {
    /* 00 */ s16 mX0;
    /* 02 */ s16 mY0;
    /* 04 */ s16 mXDotSize;
    /* 06 */ s16 mYDotSize;
} TPCalibrateParam;

#ifdef __cplusplus
extern "C" {
#endif

u32 TP_CheckError(u32 commandFlgs);
void TP_WaitBusy(u32 commandFlgs);
void TP_GetCalibratedPoint(TPData *disp, const TPData *raw);
u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 rawX1, u16 rawY1, u16 dx1, u16 dy1, u16 rawX2, u16 rawY2,
                          u16 dx2, u16 dy2);
u32 TP_GetLatestIndexInAuto(void);
void SendTouchCommand3(u32 a, u32 data);
void TP_RequestAutoSamplingStartAsync(u32 vcount, u16 frequence, TPData *samplingBufs, u32 bufSize);
void TP_SetCalibrateParam(const TPCalibrateParam *param);

#ifdef __cplusplus
}
#endif
