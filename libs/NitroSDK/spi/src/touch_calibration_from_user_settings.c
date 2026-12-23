#include "touch_calibration_from_user_settings.h"
#include "touch_panel_calibration_and_sampling.h"

// Computes the calibration from the values stored in the shared block; zeroes it when there are none or they are
// refused.
BOOL TP_GetUserInfo(TPCalibrateParam *calibrate) {
    NvramUserInfo *info = &SYSTEM_WORK->mNvramUserInfo;
    u16 rawX1;
    u16 rawY1;
    u16 rawX2;
    u16 rawY2;
    u16 dx1;
    u16 dy1;
    u16 dx2;
    u16 dy2;

    rawX1 = info->mRawX1;
    rawY1 = info->mRawY1;
    dx1 = info->mDx1;
    dy1 = info->mDy1;
    rawX2 = info->mRawX2;
    rawY2 = info->mRawY2;
    dx2 = info->mDx2;
    dy2 = info->mDy2;
    if ((rawX1 == 0 && rawX2 == 0 && rawY1 == 0 && rawY2 == 0) ||
        TP_CalcCalibrateParam(calibrate, rawX1, rawY1, dx1, dy1, rawX2, rawY2, dx2, dy2) != 0) {
        calibrate->mX0 = 0;
        calibrate->mY0 = 0;
        calibrate->mXDotSize = 0;
        calibrate->mYDotSize = 0;
        return TRUE;
    }
    return TRUE;
}
