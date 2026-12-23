#pragma once

#include "types.h"

struct Unk020f500c;

void StopAllSoundSeqs(Unk020f500c *sound, ...);
BOOL IsSoundSeqPlaying(Unk020f500c *sound);
u32 StopSoundSeq(Unk020f500c *sound, u32 fadeFrames, ...);
s32 StartSoundSeq(Unk020f500c *sound, s32 seqNo, s32 fadeFrames, ...);
void UpdateSound();
void LoadSoundHeapState(Unk020f500c *sound, s32 level);
s32 SaveSoundHeapState(Unk020f500c *sound);
s32 LoadSoundGroup(Unk020f500c *sound, s32 groupNo, ...);
void ReloadSoundArchive(Unk020f500c *sound);
s32 LoadSoundArchive(Unk020f500c *sound, const u8 *path, ...);
Unk020f500c *ReleaseSound(Unk020f500c *sound);
Unk020f500c *InitSound(Unk020f500c *sound, void *heapStart, u32 heapSize, ...);
