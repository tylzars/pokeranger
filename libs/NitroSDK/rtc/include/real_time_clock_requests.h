#pragma once

#include "types.h"
#include "registers.h"
#include "lock_word_and_bus_ownership.h"
#include "archive_register_load_and_command_queue.h"

typedef enum RTCWeek {
    RTC_WEEK_SUNDAY = 0,
    RTC_WEEK_MONDAY,
    RTC_WEEK_TUESDAY,
    RTC_WEEK_WEDNESDAY,
    RTC_WEEK_THURSDAY,
    RTC_WEEK_FRIDAY,
    RTC_WEEK_SATURDAY,
    RTC_WEEK_MAX
} RTCWeek;

typedef enum RTCAlarmStatus { RTC_ALARM_STATUS_OFF = 0, RTC_ALARM_STATUS_ON, RTC_ALARM_STATUS_MAX } RTCAlarmStatus;

typedef enum RTCResult {
    RTC_RESULT_SUCCESS = 0,
    RTC_RESULT_BUSY,
    RTC_RESULT_ILLEGAL_PARAMETER,
    RTC_RESULT_SEND_ERROR,
    RTC_RESULT_INVALID_COMMAND,
    RTC_RESULT_ILLEGAL_STATUS,
    RTC_RESULT_FATAL_ERROR,
    RTC_RESULT_MAX
} RTCResult;

// Values of the status byte in the low byte of a reply from the other processor: 0 is success, any value not listed is
// a fatal error.
enum {
    CLOCK_REPLY_STATUS_SUCCESS = 0,
    CLOCK_REPLY_STATUS_INVALID_COMMAND,
    CLOCK_REPLY_STATUS_ILLEGAL_STATUS,
    CLOCK_REPLY_STATUS_BUSY,
    CLOCK_REPLY_STATUS_FATAL_ERROR,
};

// Which request is in flight; RtcCommonCallback decodes the reply by it.
typedef enum RTCSequence {
    RTC_SEQ_GET_DATE = 0,
    RTC_SEQ_GET_TIME,
    RTC_SEQ_GET_DATETIME,
    RTC_SEQ_SET_DATE,
    RTC_SEQ_SET_TIME,
    RTC_SEQ_SET_DATETIME,
    RTC_SEQ_GET_ALARM1_STATUS,
    RTC_SEQ_GET_ALARM2_STATUS,
    RTC_SEQ_GET_ALARM_PARAM,
    RTC_SEQ_SET_ALARM1_STATUS,
    RTC_SEQ_SET_ALARM2_STATUS,
    RTC_SEQ_SET_ALARM1_PARAM,
    RTC_SEQ_SET_ALARM2_PARAM,
    RTC_SEQ_SET_HOUR_FORMAT,
    RTC_SEQ_SET_REG_STATUS2,
    RTC_SEQ_SET_REG_ADJUST,
    RTC_SEQ_MAX
} RTCSequence;

typedef void (*RTCCallback)(RTCResult result, void *arg);

typedef void (*RTCInterrupt)(void);

// The date as plain numbers: year since 2000 (0 to 99), month (1 to 12), day (1 to 31) and weekday.
typedef struct RTCDate {
    /* 00 */ u32 mYear;
    /* 04 */ u32 mMonth;
    /* 08 */ u32 mDay;
    /* 0c */ RTCWeek mWeek;
} RTCDate;

// The time of day as plain numbers.
typedef struct RTCTime {
    /* 00 */ u32 mHour;
    /* 04 */ u32 mMinute;
    /* 08 */ u32 mSecond;
} RTCTime;

// An alarm as plain numbers; mEnable has one bit each for week (1), hour (2) and minute (4).
typedef struct RTCAlarmParam {
    /* 00 */ RTCWeek mWeek;
    /* 04 */ u32 mHour;
    /* 08 */ u32 mMinute;
    /* 0c */ u32 mEnable;
} RTCAlarmParam;

// mIntrMode values this code uses: no alarm 1 interrupt, alarm 1 interrupt.
#define CLOCK_ALARM_INTR_MODE_NONE 0

#define CLOCK_ALARM_INTR_MODE_ALARM1 4

// The real time clock request being handled: mLock, mCallback with mCallbackArg, the mBuffer result words, mSequence,
// mIndex, mInterrupt and mCommonResult.
typedef struct RTCWork {
    // Nonzero while a request is in flight.
    /* 00 */ vu32 mLock;
    // Called once with the result and mCallbackArg when the request finishes (cleared first).
    /* 04 */ RTCCallback mCallback;
    // Where RtcCommonCallback writes the decoded words; the second one is for the date and time request.
    /* 08 */ void *mBuffer[2];
    /* 10 */ void *mCallbackArg;
    // Which request is in flight.
    /* 14 */ u32 mSequence;
    // Nonzero between sending a status register write and its reply.
    /* 18 */ u32 mIndex;
    // Called without arguments when command 0x30 arrives.
    /* 1c */ RTCInterrupt mInterrupt;
    // Result of the last waiting call.
    /* 20 */ RTCResult mCommonResult;
} RTCWork;

#define CLOCK_YEAR_COUNT 100
#define CLOCK_MONTH_MAX 12
#define CLOCK_DAY_MAX 31
#define CLOCK_LEAP_YEAR_MASK 3
#define CLOCK_MARCH 3

#ifdef __cplusplus
extern "C" {
#endif

void RtcCommonCallback(u32 tag, u32 data, BOOL err);
void RtcGetResultCallback(RTCResult result, void *arg);
u32 RtcBCD2HEX(u32 bcd);
RTCResult RTC_GetTimeAsync(RTCTime *time, RTCCallback callback, void *arg);
s32 GetDateAndTime(void *date, void *time);
s32 GetDateAndTimeAsync(void *date, void *time, RTCCallback callback, void *callbackArg);
s32 GetTime(void *time);
RTCResult RTC_GetDateAsync(RTCDate *date, RTCCallback callback, void *arg);
s32 GetDate(void *date);
void RTC_Init(void);
BOOL RtcSendPxiCommand(u32 command);
BOOL RTCi_WriteRawStatus2Async(void);
BOOL RTCi_ReadRawTimeAsync(void);
BOOL RTCi_ReadRawDateAsync(void);

#ifdef __cplusplus
}
#endif

extern RTCWork rtcWork;
