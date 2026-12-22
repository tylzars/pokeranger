#pragma once

#include "types.h"

struct Unk020a7828D;
struct Unk020f4fbcD;
struct UnkStruct_020a7828;

BOOL UpdateTrialConditions(UnkStruct_020a7828 *trial);
void func_020a71a4(UnkStruct_020a7828 *trial, u16 kind, u16 variant, s32 arg1, s32 arg2, s32 arg3);
void UpdateTrialSpawns(UnkStruct_020a7828 *trial);
s32 PickTrialSpawns(UnkStruct_020a7828 *trial, u16 variant, s32 spawnId, Unk020a7828D *picks, s32 count);

typedef struct Unk020f4fbcC {
    /* 0 */ Unk020f4fbcD *mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
} Unk020f4fbcC;

s32 PickUnusedGroupEntries(UnkStruct_020a7828 *trial, Unk020f4fbcC *group, Unk020a7828D *picks, s32 count);
s32 PickGroupEntries(UnkStruct_020a7828 *trial, Unk020f4fbcC *group, Unk020a7828D *picks, s32 count);
void func_020a7714(UnkStruct_020a7828 *trial);
void func_020a77a8(UnkStruct_020a7828 *trial);

typedef struct Unk020f4fbcD {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
} Unk020f4fbcD;
