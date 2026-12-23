#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"
#include "Mode/game.h"
#include "Runtime/hsn_templates.h"

// TouchSampler::mInvalidBits
#define TOUCH_SAMPLER_INVALID_X 1
#define TOUCH_SAMPLER_INVALID_Y 2
typedef struct TouchSampler {
    /* 00 */ u16 mX;
    /* 02 */ u16 mY;
    /* 04 */ u8 mSampleCount;
    /* 05 */ u8 mInvalidBits;
    /* 06 */ u8 mTouching;
    /* 07 */ u8 pad_07;
    /* 08 */ TPData mSamples[5];
} TouchSampler;

u16 GetTouchSamplerY(TouchSampler *sampler);
u16 GetTouchSamplerX(TouchSampler *sampler);
BOOL IsTouchSamplerTouching(TouchSampler *sampler);
void UpdateTouchSampler(TouchSampler *sampler);
TouchSampler *InitTouchSampler(TouchSampler *sampler, u32 sampleCount, ...);

namespace HSN {

class Controller {
public:
    Controller() : mKeys(0) {}
    virtual void ReadKeys();
    virtual u16 GetKeys();
    virtual u16 GetKeyBits(u16 mask, ...);

    /* 04 */ u16 mKeys;
};

class ControllerStd;

template <> class Singleton<ControllerStd> {
public:
    Singleton() {
        gController = (ControllerStd *) this;
    }
};

class ControllerStd : public Singleton<ControllerStd> {
public:
    ControllerStd();
    virtual void UpdateController();
    void UpdateKeys(u16 keys);

    /* 04 */ s32 mRepeatInterval;
    /* 08 */ s32 mRepeatDelay;
    /* 0c */ s32 mRepeatTimer;
    /* 10 */ u16 mPressedKeys;
    /* 12 */ u16 mReleasedKeys;
    /* 14 */ u16 mRepeatKeys;
    /* 16 */ u16 mHeldKeys;
    /* 18 */ TouchSampler mTouchSampler;
};

} // namespace HSN
