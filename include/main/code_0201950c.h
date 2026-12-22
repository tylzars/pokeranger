#pragma once

#include "types.h"

struct Unk020194b0;
struct Unk0201a5c8;
struct Unk020f18ac;
struct Unk020f18acB;

struct Unk02014c24;

struct Unk020dd284 {
    /* 0x0 */ u32 mUnk_00;
    /* 0x4 */ s32 mUnk_04;
};

struct Unk020dd264 {
    /* 0x00 */ const char *mUnk_00[8];
};

extern const Unk020dd264 gDeliveryMissionPaths;

void func_0201950c(Unk020194b0 *record);
void func_02019520(Unk020194b0 *record);
void func_02019550(Unk020194b0 *record);
Unk020f18acB *func_02019664(Unk020194b0 *record);
void func_020196dc(Unk020194b0 *record, u32 points);
u32 func_02019754(Unk020194b0 *record);
u32 func_0201979c(Unk020194b0 *record);
u8 func_020197e8(Unk020194b0 *record);
u32 func_02019824(Unk020194b0 *record);
u32 func_0201984c(Unk020194b0 *record);
void func_020198a0(Unk020194b0 *record, s32 hundredths);
void func_020198ec(Unk020194b0 *record, s32 value);
void func_02019920(Unk020194b0 *record, s32 value);
void func_02019940(Unk020194b0 *record, s32 value);
void func_02019960(Unk020194b0 *record, Unk02014c24 *save);
void LoadPlayerRecord(Unk020194b0 *record, Unk02014c24 *save);
u32 GetPlayerType(Unk020194b0 *record);
void func_02019cf8(Unk020f18ac *game);
Unk02014c24 *func_02019d08(Unk020f18ac *game);
void func_02019d14(Unk020f18ac *game, Unk02014c24 *save);
void func_02019e10(Unk02014c24 *save);
void func_02019fcc(Unk020f18ac *game);
void func_02019ff8();
void func_0201a08c(Unk0201a5c8 *stats);
