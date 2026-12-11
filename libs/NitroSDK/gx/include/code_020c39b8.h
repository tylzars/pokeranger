#pragma once

#include "registers.h"
#include "types.h"

// Whole number to fixed-point and back (12 fraction bits).
#define INT_TO_Q12(x) ((x) << 12)

#ifdef __cplusplus
extern "C" {
#endif

void G2x_SetBlendBrightness_(vu16 *reg, u32 plane, s32 brightness);
void G2x_SetBlendAlpha_(vu16 *reg, u32 plane1, int plane2, u32 ev1, int ev2);
void G2x_SetBGyAffine_(vu16 *reg, const s32 *mtx, s32 centerX, s32 centerY, s32 x1, s32 y1);
s32 G3X_GetMtxStackLevelPJ(s32 *level);
s32 G3X_GetMtxStackLevelPV(s32 *level);
void G3X_SetClearColor(u32 rgb, u32 alpha, u16 depth, u32 polygonID, s32 fog);
void G3X_SetToonTable(const u16 *toonTable);
void G3X_ResetMtxStack(void);
void G3X_InitMtxStack(void);
void G3X_Reset(void);
void G3_RotZ(s32 a, s32 b);

#ifdef __cplusplus
}
#endif
