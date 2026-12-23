#include "real_time_clock_requests.h"
#include "arm_fifo_messaging.h"
#include "processor_fifo_link_init.h"
#include "interrupt_and_copy_declarations.h"
#include "backup_lock_and_date_time_command.h"
#include "real_time_clock_request_wait.h"

// Sends the command that reads the date word.
BOOL RTCi_ReadRawDateAsync(void) {
    return RtcSendPxiCommand(0x11);
}

BOOL RTCi_ReadRawTimeAsync(void) {
    return RtcSendPxiCommand(0x12);
}

// Sends the command that writes status register 2.
BOOL RTCi_WriteRawStatus2Async(void) {
    return RtcSendPxiCommand(0x27);
}

// Sends command number command on tag 5; TRUE when the FIFO took the word.
BOOL RtcSendPxiCommand(u32 command) {
    return PXI_SendWordByFifo(5, (command << 8) & 0x7f00, 0) >= 0;
}

static u16 gRtcInitialized;

RTCWork rtcWork;

void RTC_Init(void) {
    if (gRtcInitialized != 0) {
        return;
    }
    gRtcInitialized = 1;
    rtcWork.mLock = 0;
    rtcWork.mCallback = 0;
    rtcWork.mInterrupt = 0;
    rtcWork.mBuffer[0] = 0;
    rtcWork.mBuffer[1] = 0;
    InitFifoLink();
    while (PXI_IsCallbackReady(5, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}

// Reads the date into date; callback is called with the result and arg when the reply is in.
RTCResult RTC_GetDateAsync(RTCDate *date, RTCCallback callback, void *arg) {
    OSIntrMode enabled;

    enabled = OS_DisableInterrupts();
    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    rtcWork.mSequence = RTC_SEQ_GET_DATE;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = date;
    rtcWork.mCallback = callback;
    rtcWork.mCallbackArg = arg;
    return RTCi_ReadRawDateAsync() != 0 ? RTC_RESULT_SUCCESS : RTC_RESULT_SEND_ERROR;
}

s32 GetDate(void *date) {
    rtcWork.mCommonResult = RTC_GetDateAsync(date, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        WaitRtcRequestDone();
    }
    return rtcWork.mCommonResult;
}

RTCResult RTC_GetTimeAsync(RTCTime *time, RTCCallback callback, void *arg) {
    u32 enabled = OS_DisableInterrupts();

    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    rtcWork.mSequence = 1;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = time;
    rtcWork.mCallback = callback;
    rtcWork.mCallbackArg = arg;
    if (RTCi_ReadRawTimeAsync() != 0) {
        return RTC_RESULT_SUCCESS;
    }
    return RTC_RESULT_SEND_ERROR;
}

s32 GetTime(void *time) {
    rtcWork.mCommonResult = RTC_GetTimeAsync(time, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        WaitRtcRequestDone();
    }
    return rtcWork.mCommonResult;
}

s32 GetDateAndTimeAsync(void *date, void *time, RTCCallback callback, void *callbackArg) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    rtcWork.mSequence = 2;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = date;
    rtcWork.mBuffer[1] = time;
    rtcWork.mCallback = callback;
    rtcWork.mCallbackArg = callbackArg;
    if (SendReadDateTimeCommand() != 0) {
        return RTC_RESULT_SUCCESS;
    }
    return RTC_RESULT_SEND_ERROR;
}

s32 GetDateAndTime(void *date, void *time) {
    rtcWork.mCommonResult = GetDateAndTimeAsync(date, time, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        WaitRtcRequestDone();
    }
    return rtcWork.mCommonResult;
}

// Receives the reply of the other processor: decodes the shared date and time words into the buffer by mSequence,
// then ends the request and calls its callback.
void RtcCommonCallback(u32 tag, u32 data, BOOL err) {
    u8 pxiCommand;
    u32 status;
    RTCResult result;
    RTCDate *date;
    RTCTime *time;
    RTCAlarmParam *alarm;
    RTCAlarmStatus *alarmStatus;
    RTCCallback callback;

    if (err != 0) {
        if (rtcWork.mIndex != 0) {
            rtcWork.mIndex = 0;
        }
        if (rtcWork.mLock != 0) {
            rtcWork.mLock = 0;
        }
        callback = rtcWork.mCallback;
        if (callback != 0) {
            rtcWork.mCallback = 0;
            callback(RTC_RESULT_FATAL_ERROR, rtcWork.mCallbackArg);
        }
        return;
    }
    pxiCommand = (data & 0x7f00) >> 8;
    status = data & 0xff;
    if (pxiCommand == 0x30) {
        if (rtcWork.mInterrupt != 0) {
            rtcWork.mInterrupt();
        }
        return;
    }
    if (status == CLOCK_REPLY_STATUS_SUCCESS) {
        result = RTC_RESULT_SUCCESS;
        switch (rtcWork.mSequence) {
            case RTC_SEQ_GET_DATE:
                date = rtcWork.mBuffer[0];
                date->mYear = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mDate.mYear);
                date->mMonth = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mDate.mMonth);
                date->mDay = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mDate.mDay);
                date->mWeek = SYSTEM_WORK->mRealTimeClock.mDate.mWeek;
                break;
            case RTC_SEQ_GET_TIME:
                time = rtcWork.mBuffer[0];
                time->mHour = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mTime.mValue.mHour);
                time->mMinute = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mTime.mValue.mMinute);
                time->mSecond = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mTime.mValue.mSecond);
                break;
            case RTC_SEQ_GET_DATETIME:
                date = rtcWork.mBuffer[0];
                date->mYear = RtcBCD2HEX(*(u32 *) HW_REAL_TIME_CLOCK_BUF & 0xff);
                date->mMonth = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mDate.mMonth);
                date->mDay = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mDate.mDay);
                date->mWeek = SYSTEM_WORK->mRealTimeClock.mDate.mWeek;
                time = rtcWork.mBuffer[1];
                time->mHour = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mTime.mValue.mHour);
                time->mMinute = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mTime.mValue.mMinute);
                time->mSecond = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mTime.mValue.mSecond);
                break;
            case RTC_SEQ_SET_DATE:
            case RTC_SEQ_SET_TIME:
            case RTC_SEQ_SET_DATETIME:
            case RTC_SEQ_SET_ALARM1_PARAM:
            case RTC_SEQ_SET_ALARM2_PARAM:
            case RTC_SEQ_SET_HOUR_FORMAT:
            case RTC_SEQ_SET_REG_STATUS2:
            case RTC_SEQ_SET_REG_ADJUST:
                break;
            case RTC_SEQ_GET_ALARM1_STATUS:
                alarmStatus = rtcWork.mBuffer[0];
                switch (SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntrMode) {
                    case CLOCK_ALARM_INTR_MODE_ALARM1:
                        alarmStatus[0] = RTC_ALARM_STATUS_ON;
                        break;
                    default:
                        alarmStatus[0] = RTC_ALARM_STATUS_OFF;
                        break;
                }
                break;
            case RTC_SEQ_GET_ALARM2_STATUS:
                alarmStatus = rtcWork.mBuffer[0];
                if (SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntr2Mode) {
                    alarmStatus[0] = RTC_ALARM_STATUS_ON;
                } else {
                    alarmStatus[0] = RTC_ALARM_STATUS_OFF;
                }
                break;
            case RTC_SEQ_GET_ALARM_PARAM:
                alarm = rtcWork.mBuffer[0];
                alarm->mWeek = SYSTEM_WORK->mRealTimeClock.mAlarm.mValue.mWeek;
                alarm->mHour = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mAlarm.mValue.mHour);
                alarm->mMinute = RtcBCD2HEX(SYSTEM_WORK->mRealTimeClock.mAlarm.mValue.mMinute);
                alarm->mEnable = 0;
                if (SYSTEM_WORK->mRealTimeClock.mAlarm.mValue.mWe) {
                    alarm->mEnable += 1;
                }
                if (SYSTEM_WORK->mRealTimeClock.mAlarm.mValue.mHe) {
                    alarm->mEnable += 2;
                }
                if (SYSTEM_WORK->mRealTimeClock.mAlarm.mValue.mMe) {
                    alarm->mEnable += 4;
                }
                break;
            case RTC_SEQ_SET_ALARM1_STATUS:
                if (rtcWork.mIndex == 0) {
                    if (*(RTCAlarmStatus *) rtcWork.mBuffer[0] == RTC_ALARM_STATUS_ON) {
                        if (SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntrMode != CLOCK_ALARM_INTR_MODE_ALARM1) {
                            rtcWork.mIndex++;
                            SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntrMode = CLOCK_ALARM_INTR_MODE_ALARM1;
                            if (RTCi_WriteRawStatus2Async() == 0) {
                                result = RTC_RESULT_SEND_ERROR;
                                rtcWork.mIndex = 0;
                            }
                        }
                    } else {
                        if (SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntrMode != CLOCK_ALARM_INTR_MODE_NONE) {
                            rtcWork.mIndex++;
                            SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntrMode = CLOCK_ALARM_INTR_MODE_NONE;
                            if (RTCi_WriteRawStatus2Async() == 0) {
                                result = RTC_RESULT_SEND_ERROR;
                                rtcWork.mIndex = 0;
                            }
                        }
                    }
                } else {
                    rtcWork.mIndex = 0;
                }
                break;
            case RTC_SEQ_SET_ALARM2_STATUS:
                if (rtcWork.mIndex == 0) {
                    if (*(RTCAlarmStatus *) rtcWork.mBuffer[0] == RTC_ALARM_STATUS_ON) {
                        if (SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntr2Mode == 0) {
                            rtcWork.mIndex++;
                            SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntr2Mode = 1;
                            if (RTCi_WriteRawStatus2Async() == 0) {
                                result = RTC_RESULT_SEND_ERROR;
                                rtcWork.mIndex = 0;
                            }
                        }
                    } else {
                        if (SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntr2Mode != 0) {
                            rtcWork.mIndex++;
                            SYSTEM_WORK->mRealTimeClock.mStatus2.mValue.mIntr2Mode = 0;
                            if (RTCi_WriteRawStatus2Async() == 0) {
                                result = RTC_RESULT_SEND_ERROR;
                                rtcWork.mIndex = 0;
                            }
                        }
                    }
                } else {
                    rtcWork.mIndex = 0;
                }
                break;
            default:
                rtcWork.mIndex = 0;
                result = RTC_RESULT_INVALID_COMMAND;
                break;
        }
    } else {
        rtcWork.mIndex = 0;
        switch (status) {
            case CLOCK_REPLY_STATUS_INVALID_COMMAND:
                result = RTC_RESULT_INVALID_COMMAND;
                break;
            case CLOCK_REPLY_STATUS_ILLEGAL_STATUS:
                result = RTC_RESULT_ILLEGAL_STATUS;
                break;
            case CLOCK_REPLY_STATUS_BUSY:
                result = RTC_RESULT_BUSY;
                break;
            case CLOCK_REPLY_STATUS_SUCCESS:
            case CLOCK_REPLY_STATUS_FATAL_ERROR:
            default:
                result = RTC_RESULT_FATAL_ERROR;
                break;
        }
    }
    if (rtcWork.mIndex != 0) {
        return;
    }
    if (rtcWork.mLock != 0) {
        rtcWork.mLock = 0;
    }
    callback = rtcWork.mCallback;
    if (callback != 0) {
        rtcWork.mCallback = 0;
        callback(result, rtcWork.mCallbackArg);
    }
}

u32 RtcBCD2HEX(u32 bcd) {
    u32 hex;
    u32 scale;
    s32 digitIndex;

    hex = 0;
    for (digitIndex = 0; digitIndex < 8; digitIndex++) {
        if (((bcd >> (digitIndex * 4)) & 0xf) >= 10) {
            return 0;
        }
    }
    scale = 1;
    for (digitIndex = 0; digitIndex < 8; digitIndex++) {
        hex += scale * ((bcd >> (digitIndex * 4)) & 0xf);
        scale *= 10;
    }
    return hex;
}

void RtcGetResultCallback(RTCResult result, void *arg) {
    rtcWork.mCommonResult = result;
}
