#pragma once

#include "types.h"

struct Unk02001af4;
struct InputMgr;

extern "C" s32 GetTime(void *a);
u32 ComputeRandomFromMacAndTime();
void SplitIntoFourDigitGroups(u32 value, u32 *low, u32 *high);
u32 GetLastFourMacBytes(u8 *mac);
void UpdateInputStates(InputMgr *input, u32 updateMask, u16 *firstInput, u16 *secondInput);
void UpdateDemoPen(InputMgr *input);
BOOL IsDemoPenFinished(InputMgr *input);
void StartDemoPen(InputMgr *input, s32 pathSet);
void SetDemoPenEnabled(InputMgr *input, s32 enabled);
BOOL IsBit3KeyPressed(Unk02001af4 *state);
void UpdateInputState(Unk02001af4 *state, u16 *input);
void UpdateInputStateEmpty(Unk02001af4 *state);
u16 GetRepeatKeys(Unk02001af4 *state);
u32 GetReleasedKeys(Unk02001af4 *state);
