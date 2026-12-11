#pragma once

#include "types.h"

typedef void (*SNDAlarmHandler)(void *);

#ifdef __cplusplus
extern "C" {
#endif

void SND_SetChannelVolume(u32 chBitMask, int volume, int shift);
void SND_UnlockChannel(u32 chBitMask, u32 flags);
void SND_LockChannel(u32 chBitMask, u32 flags);
void SND_SetupAlarm(int alarmNo, u32 tick, u32 period, SNDAlarmHandler handler, void *arg);
void SND_StopTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void SND_StartTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask);
void SND_SetTrackPan(int playerNo, u32 trackBitMask, int pan);
void SND_SetTrackPitch(int playerNo, u32 trackBitMask, int pitch);
void SND_SetPlayerChannelPriority(int playerNo, int prio);
void SND_SetPlayerVolume(int playerNo, int volume);
void SND_StartPreparedSeq(int playerNo);
void SND_PrepareSeq(int playerNo, const void *base, u32 offset, const void *bank);
void SND_StopSeq(int playerNo);

#ifdef __cplusplus
}
#endif
