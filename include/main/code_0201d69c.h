#pragma once

#include "types.h"

class BgHandle {
public:
    BgHandle();
    virtual ~BgHandle();
    virtual void SetupHandleBg();
    virtual void ReleaseBg();
    /* 04 */ u8 mIsRegistered;
    /* 05 */ u8 mIsSetUp;
    /* 06 */ s16 mBg;
    /* 08 */ u32 mPriority;
};
