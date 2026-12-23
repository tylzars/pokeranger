#pragma once

#include "types.h"
#include "sound_main_init_and_channel_locks.h"
#include "code_020bca1c.h"

struct SoundMgr;

void SetSoundHandlePan(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 pan, ...);
void SetSoundHandlePitch(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 pitch, ...);
void SetSoundHandleVolume(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 volume, ...);
BOOL IsSoundHandlePlaying(SoundMgr *sound, NNSSndSeqPlayer **handle);
void StopSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, u32 fadeFrames, ...);
BOOL StartSoundSeqArc(SoundMgr *sound, NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index, ...);
