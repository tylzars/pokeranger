#pragma once

#include "types.h"
#include "code_020bc990.h"

struct Unk020f500c;

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif
void func_020b7b9c(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pan, ...);
void func_020b7bcc(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pitch, ...);
void func_020b7bf0(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 volume, ...);
s32 func_020b7c0c(Unk020f500c *sound, NNSSndSeqPlayer **handle);
void func_020b7c28(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 fadeFrames, ...);
s32 func_020b7c44(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index, ...);
