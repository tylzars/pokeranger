#pragma once

#include "types.h"
#include "power_management_commands.h"
#include "linked_list_ops.h"

typedef void (*NNSSndStrmCallback)(s32 status, s32 numChannels, void *buffer[], u32 len, u32 format, void *arg);

typedef struct NNSSndStrm {
    /* 00 */ u8 mLink[8];
    /* 08 */ PMSleepCallbackInfo mPreSleepInfo;
    /* 14 */ PMSleepCallbackInfo mPostSleepInfo;
    /* 20 */ u32 mFormat;
    /* 24 */ s32 mActiveFlag : 1;
    /* 24 */ s32 mStartFlag : 1;
    /* 24 */ s32 mUnk_24_2 : 30;
    /* 28 */ u32 mChBufLen;
    /* 2c */ s32 mInterval;
    /* 30 */ NNSSndStrmCallback mCallback;
    /* 34 */ void *mCallbackArg;
    /* 38 */ s32 mCurBuffer;
    /* 3c */ s32 mVolume;
    /* 40 */ s32 mAlarmNo;
    /* 44 */ u32 mChBitMask;
    /* 48 */ s32 mNumChannels;
    /* 4c */ u8 mChannelNo[0x10];
} NNSSndStrm;

#ifdef __cplusplus
extern "C" {
#endif

void ShutdownStrm(NNSSndStrm *stream);
void ForceStopStrm(NNSSndStrm *stream);

#ifdef __cplusplus
}
#endif

typedef struct NNSSndStrmChannel {
    /* 00 */ void *mBuffer;
    /* 04 */ s32 mVolume;
} NNSSndStrmChannel;

#ifdef __cplusplus
extern "C" {
#endif

void NNS_SndStrmSetVolume(NNSSndStrm *stream, s32 volume);
void NNS_SndStrmStop(NNSSndStrm *stream);
void NNS_SndStrmStart(NNSSndStrm *stream);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void NNS_SndStrmFreeChannel(NNSSndStrm *stream);

#ifdef __cplusplus
}
#endif

extern NNSSndStrmChannel sStrmChannel[16];

#ifdef __cplusplus
extern "C" {
#endif

void func_020bd43c(NNSSndStrm *stream);
void func_020bd490(NNSSndStrm *stream, s32 status);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020bd548(NNSSndStrm *stream);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_020bd60c(NNSSndStrm *stream, s32 index, u32 value);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

BOOL func_020bd750(NNSSndStrm *stream, u32 b, void *c, u32 d, s32 e, s32 f, NNSSndStrmCallback g, void *h);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

BOOL func_020bd950(NNSSndStrm *stream, s32 count, u8 *channels);

#ifdef __cplusplus
}
#endif

extern NNSFndList sStrmList;

#ifdef __cplusplus
extern "C" {
#endif

void func_020bd9b4(NNSSndStrm *stream);

#ifdef __cplusplus
}
#endif
