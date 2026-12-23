#include "microphone_start_stop_and_sleep_callbacks.h"
#include "code_020cdee0.h"

void MicCommonCallback(u32 tag, u32 data, u32 err) {
    u32 command;
    u32 status;
    u32 result;
    void (*callback)(u32, u32);
    if (err != 0) {
        if (micWork.mLock != 0) {
            micWork.mLock = 0;
        }
        callback = micWork.mCallback;
        if (callback != 0) {
            micWork.mCallback = 0;
            callback(6, micWork.mCallbackArg);
        }
    }
    status = (u16) (data & 0xff);
    command = (u16) ((data & 0x7f00) >> 8);
    switch (status) {
        case 0:
            result = 0;
            break;

        case 1:
            result = 4;
            break;

        case 2:
            result = 2;
            break;

        case 3:
            result = 5;
            break;

        case 4:
            result = 1;
            break;

        default:
            result = 6;
            break;
    }

    if (command == 0x51) {
        if (micWork.mFull != 0) {
            micWork.mFull(result, micWork.mFullArg);
        }
        return;
    }
    if (command == 0x40) {
        if (micWork.mDstBuf != 0) {
            *micWork.mDstBuf = ((OSSystemWork *) 0x027ffc00)->mMicSamplingData;
        }
    }
    if (micWork.mLock != 0) {
        micWork.mLock = 0;
    }
    callback = micWork.mCallback;
    if (callback != 0) {
        micWork.mCallback = 0;
        callback(result, micWork.mCallbackArg);
    }
}
