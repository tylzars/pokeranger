#pragma once

#include "types.h"

void ApplyLineScrollWave(s32 line, s32 layer);
void WriteShiftedBgAffineX(s32 layer, s32 shift);
void SetMainBg1Offset(s32 x, s32 y);
void SetMainBg2Offset(s32 x, s32 y);
void SetMainBg0Offset(s32 x, s32 y);
void SetMainBg3Offset(s32 x, s32 y);
void SetSubBg0Offset(s32 x, s32 y);
void SetSubBg1Offset(s32 x, s32 y);
void SetSubBg2Offset(s32 x, s32 y);
void SetSubBg3Offset(s32 x, s32 y);
void SetLineScrollLayerAffine(s32 layer, s32 affine);
BOOL GetLineScrollLayerAffine(s32 layer);
void SetLineScrollLayerType(s32 layer, s32 type);
