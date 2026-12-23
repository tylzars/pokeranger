#pragma once

#include "types.h"

struct SoundMgr;

void StopAllSoundSeqs(SoundMgr *sound, ...);
BOOL IsSoundSeqPlaying(SoundMgr *sound);
u32 StopSoundSeq(SoundMgr *sound, u32 fadeFrames, ...);
BOOL StartSoundSeq(SoundMgr *sound, s32 seqNo, s32 fadeFrames, ...);
void UpdateSound();
void LoadSoundHeapState(SoundMgr *sound, s32 level);
s32 SaveSoundHeapState(SoundMgr *sound);
BOOL LoadSoundGroup(SoundMgr *sound, s32 groupNo, ...);
void ReloadSoundArchive(SoundMgr *sound);
BOOL LoadSoundArchive(SoundMgr *sound, const u8 *path, ...);
SoundMgr *ReleaseSound(SoundMgr *sound);
SoundMgr *InitSound(SoundMgr *sound, void *heapStart, u32 heapSize, ...);
