#pragma once

#include "types.h"

struct Unk020f500c;

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif
void func_020b7ce0(Unk020f500c *sound, ...);
s32 func_020b7cfc(Unk020f500c *sound);
u32 func_020b7d1c(Unk020f500c *sound, u32 fadeFrames, ...);
s32 func_020b7d44(Unk020f500c *sound, s32 seqNo, s32 fadeFrames, ...);
void UpdateSound();
void func_020b7dfc(Unk020f500c *sound, s32 level);
s32 func_020b7e20(Unk020f500c *sound);
s32 func_020b7e40(Unk020f500c *sound, s32 groupNo, ...);
void func_020b7e74(Unk020f500c *sound);
s32 func_020b7e90(Unk020f500c *sound, s32 path, ...);
Unk020f500c *ReleaseSound(Unk020f500c *sound);
Unk020f500c *func_020b7ee4(Unk020f500c *sound, void *heapStart, u32 heapSize, ...);
