#include "Input/touch_and_keys.h"
#include "Math/hardware_divide.h"
#include "registers.h"
#include "touch_panel_calibration_and_sampling.h"
#include "touch_calibration_from_user_settings.h"
#include "touch_panel_init_and_replies.h"
#include "fixed_divide_and_square_root.h"
#include "Mode/game.h"
#include "Input/input_mgr_and_random_player_id.h"

#pragma thumb on

#pragma optimization_level 0
TouchSampler *InitTouchSampler(TouchSampler *sampler, u32 sampleCount, ...) {
    TPCalibrateParam calibration;
    s32 i;
    sampler->mX = 0x80;
    sampler->mY = 0x60;
    sampler->mSampleCount = sampleCount;
    sampler->mInvalidBits = 0;
    sampler->mTouching = 0;
    for (i = 0; i < 4; i++) {
        sampler->mSamples[i].mTouch = 0;
        sampler->mSamples[i].mValidity = 3;
    }
    TP_Init();
    if (TP_GetUserInfo(&calibration) == FALSE) {
        TP_CalcCalibrateParam(&calibration, 0x2d6, 0x393, 0x20, 0x20, 0xcfa, 0xc0c, 0xe0, 0xa0);
        TP_SetCalibrateParam(&calibration);
    } else {
        TP_SetCalibrateParam(&calibration);
    }
    SendTouchCommand3(6, 0x14);
    TP_WaitBusy(8);
    if (TP_CheckError(8) != 0) {
        0;
    }
    TP_RequestAutoSamplingStartAsync(0, sampleCount, sampler->mSamples, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2) != 0) {
        0;
    }
    return sampler;
}

// Averages the valid samples of each axis.
void UpdateTouchSampler(TouchSampler *sampler) {
    s32 countX = 0;
    s32 countY = 0;
    s32 sumX = 0;
    s32 sumY = 0;
    u8 isDividing;
    TPData point;
    s32 latestIndex;
    s32 i;
    s32 index;
    sampler->mInvalidBits = 0;
    isDividing = 0;
    latestIndex = TP_GetLatestIndexInAuto();
    for (i = 0; i < sampler->mSampleCount; i++) {
        index = latestIndex - i;
        if (index < 0) {
            index += 5;
        }
        TP_GetCalibratedPoint(&point, &sampler->mSamples[index]);
        if (point.mTouch != 0) {
            if ((point.mValidity & 1) == 0) {
                sumX += ((u16 *) &point)[0];
                countX++;
            }
            if ((point.mValidity & 2) == 0) {
                sumY += ((u16 *) &point)[1];
                countY++;
            }
        }
    }
    switch (countX) {
        case 0:
            sampler->mInvalidBits = TOUCH_SAMPLER_INVALID_X;
            break;
        case 1:
            sampler->mX = sumX;
            break;
        case 2:
            sampler->mX = sumX >> 1;
            break;
        case 3:
            StartDivide(sumX, countX);
            isDividing = 1;
            break;
        case 4:
            sampler->mX = sumX >> 2;
            break;
        default:
            0;
            break;
    }
    switch (countY) {
        case 0:
            sampler->mInvalidBits |= TOUCH_SAMPLER_INVALID_Y;
            break;
        case 1:
            sampler->mY = sumY;
            break;
        case 2:
            sampler->mY = sumY >> 1;
            break;
        case 3:
            if (isDividing != 0) {
                sampler->mX = GetDivideQuotient();
                isDividing = 0;
            }
            sampler->mY = FX_DivS32(sumY, countY);
            break;
        case 4:
            sampler->mY = sumY >> 2;
            break;
        default:
            0;
            break;
    }
    if ((sampler->mInvalidBits & (TOUCH_SAMPLER_INVALID_X | TOUCH_SAMPLER_INVALID_Y)) != 0) {
        sampler->mTouching = FALSE;
    } else {
        sampler->mTouching = TRUE;
    }
    if (isDividing != 0) {
        sampler->mX = GetDivideQuotient();
    }
}

BOOL IsTouchSamplerTouching(TouchSampler *sampler) {
    if (sampler->mTouching != 0) {
        return TRUE;
    }
    return FALSE;
}

u16 GetTouchSamplerX(TouchSampler *sampler) {
    return sampler->mX;
}

u16 GetTouchSamplerY(TouchSampler *sampler) {
    return sampler->mY;
}

void HSN::Controller::ReadKeys() {
    mKeys = ((reg_PAD_KEYINPUT | SYSTEM_WORK_PTR->mButtonXY) ^ 0x2fff) & 0x2fff;
}

HSN::ControllerStd::ControllerStd() {
    mRepeatInterval = 6;
    mRepeatDelay = 0x3c;
    mRepeatTimer = 0;
    mPressedKeys = 0;
    mReleasedKeys = 0;
    mRepeatKeys = 0;
    InitTouchSampler(&mTouchSampler, 4);
}

static inline u16 ReadControllerKeys(void) {
    return ((reg_PAD_KEYINPUT | SYSTEM_WORK_PTR->mButtonXY) ^ 0x2fff) & 0x2fff;
}

void HSN::ControllerStd::UpdateController() {
    UpdateTouchSampler(&mTouchSampler);
    if (IsTouchSamplerTouching(&mTouchSampler) != FALSE) {
        UpdateKeys(ReadControllerKeys() | KEY_TOUCH);
    } else {
        UpdateKeys(ReadControllerKeys());
    }
    UpdateTouchSampler(&mTouchSampler);
}

// A change of keys repeats at once; held keys repeat after mRepeatDelay, then every mRepeatInterval.
void HSN::ControllerStd::UpdateKeys(u16 keys) {
    u16 changed;
    changed = keys ^ mHeldKeys;
    mPressedKeys = keys & changed;
    mReleasedKeys = mHeldKeys & changed;
    if (mHeldKeys != keys) {
        mRepeatKeys = keys;
        mRepeatTimer = mRepeatDelay;
    } else {
        mRepeatTimer--;
        if (mRepeatTimer == 0) {
            mRepeatKeys = keys;
            mRepeatTimer = mRepeatInterval;
        } else {
            mRepeatKeys = 0;
        }
    }
    mHeldKeys = keys;
}

u16 HSN::Controller::GetKeys() {
    return mKeys;
}

u16 HSN::Controller::GetKeyBits(u16 mask, ...) {
    return mask & mKeys;
}
