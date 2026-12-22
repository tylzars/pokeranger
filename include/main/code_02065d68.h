#pragma once

#include "types.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"

struct Unk020f458c;

void func_02065d68(Unk020f458c *mgr, u32 layerMask, s32 speed, s32 frameCount, s32 priority);
void func_02065e30(Unk020f458c *mgr, u32 layerMask, s32 amplitude, s32 frequencyShift, s32 speed, s32 offsetLimit,
                   s32 priority);
s32 IsLineScrollLayerAffine(Unk020f458c *mgr, s32 layer);
void func_02065f48(Unk020f458c *mgr, s32 enabled);
void func_02065f9c(Unk020f458c *mgr);
void UpdateLineScrollSplit(Unk020f458c *mgr, s32 layer);
void UpdateLineScrollWave(Unk020f458c *mgr, s32 layer);
Unk020f458c *func_020662ec(Unk020f458c *mgr);
