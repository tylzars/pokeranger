#pragma once

#include "types.h"
#include "sound_archive_open_and_lookup.h"

void SetCurrentSoundArchive(NNSSndArc *sound, ...);

struct SoundMgr;

void SetSoundHandlePan(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 pan, ...);
void SetSoundHandlePitch(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 pitch, ...);
void SetSoundHandleVolume(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 volume, ...);
BOOL IsSoundHandlePlaying(SoundMgr *sound, NNSSndSeqPlayer **handle);
void StopSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, u32 fadeFrames, ...);
BOOL StartSoundSeqArc(SoundMgr *sound, NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index, ...);

struct SoundMgr;

void ReleaseSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...);

struct SoundMgr;

void InitSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...);

void SetCurrentSoundArchiveWrapper(NNSSndArc *sound, ...);
