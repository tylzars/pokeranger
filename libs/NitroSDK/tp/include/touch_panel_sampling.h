#pragma once

#include "registers.h"
#include "types.h"
#include "file_archive_access_2.h"

typedef struct TPData {
    /* 00 */ s16 mX;
    /* 02 */ s16 mY;
    /* 04 */ u16 mTouch;
    /* 06 */ u16 mValidity;
} TPData;

typedef struct Unk02096178Calib {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
} Unk02096178Calib;

typedef struct TouchPanelSamplingState {
    /* 00 */ void (*mUnk_00)(u32, u32, u32);
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ TPData *mUnk_10;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u8 mUnk_16[2];
    /* 18 */ Unk02096178Calib mUnk_18;
    /* 30 */ u16 mUnk_30;
    /* 32 */ vu16 mUnk_32;
    /* 34 */ vu16 mUnk_34;
    /* 36 */ vu16 mUnk_36;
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
void TP_GetCalibratedPoint(TPData *disp, TPData *raw);
u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 rawX1, u16 rawY1, u16 dx1, u16 dy1, u16 rawX2, u16 rawY2,
                          u16 dx2, u16 dy2);
u32 TP_GetLatestIndexInAuto(void);
void func_020cd50c(u32 a, u32 b);

#ifdef __cplusplus
}
#endif
