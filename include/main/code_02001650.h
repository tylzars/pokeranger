#pragma once

#include "types.h"

struct Unk02001af4;
struct UnkStruct_020f1878;

extern "C" s32 func_020cf2f4(void *a);
u32 ComputeRandomFromMacAndTime();
void func_020016e0(u32 value, u32 *low, u32 *high);
u32 GetLastFourMacBytes(u8 *mac);
void UpdateInputStates(UnkStruct_020f1878 *input, u32 updateMask, u16 *firstInput, u16 *secondInput);
void UpdateDemoPen(UnkStruct_020f1878 *input);
s32 func_02001850(UnkStruct_020f1878 *input);
void func_02001870(UnkStruct_020f1878 *input, s32 pathSet);
void func_0200188c(UnkStruct_020f1878 *input, s32 enabled);
int func_02001a04(Unk02001af4 *state);
void UpdateInputState(Unk02001af4 *state, u16 *input);
void func_02001ab8(Unk02001af4 *state);
u16 func_02001aec(Unk02001af4 *state);
u32 func_02001af0(Unk02001af4 *state);
