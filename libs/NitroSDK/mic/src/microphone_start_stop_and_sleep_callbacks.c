#include "microphone_start_stop_and_sleep_callbacks.h"
#include "code_020cdee0.h"

void MicCommonCallback(u32 tag, u32 data, u32 err) {
    u32 e;
    u32 d;
    u32 g;
    void (*f)(u32, u32);
    if (err != 0) {
        if (micWork.mLock != 0) {
            micWork.mLock = 0;
        }
        f = micWork.mCallback;
        if (f != 0) {
            micWork.mCallback = 0;
            f(6, micWork.mCallbackArg);
        }
    }
    d = (u16) (data & 0xff);
    e = (u16) ((data & 0x7f00) >> 8);
    switch (d) {
        case 0:
            g = 0;
            break;

        case 1:
            g = 4;
            break;

        case 2:
            g = 2;
            break;

        case 3:
            g = 5;
            break;

        case 4:
            g = 1;
            break;

        default:
            g = 6;
            break;
    }

    if (e == 0x51) {
        if (micWork.mFull != 0) {
            micWork.mFull(g, micWork.mFullArg);
        }
        return;
    }
    if (e == 0x40) {
        if (micWork.mDstBuf != 0) {
            *micWork.mDstBuf = ((OSSystemWork *) 0x027ffc00)->mMicSamplingData;
        }
    }
    if (micWork.mLock != 0) {
        micWork.mLock = 0;
    }
    f = micWork.mCallback;
    if (f != 0) {
        micWork.mCallback = 0;
        f(g, micWork.mCallbackArg);
    }
}
