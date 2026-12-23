#pragma once

#include "types.h"
#include "code_020bc990.h"

struct Unk020f500c;

void SetSoundHandlePan(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pan, ...);
void SetSoundHandlePitch(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pitch, ...);
void SetSoundHandleVolume(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 volume, ...);
BOOL IsSoundHandlePlaying(Unk020f500c *sound, NNSSndSeqPlayer **handle);
void StopSoundHandle(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 fadeFrames, ...);
BOOL StartSoundSeqArc(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index, ...);
