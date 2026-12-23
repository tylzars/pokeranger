#pragma once

#include "types.h"
#include "Menu/menu_screens.h"

struct InputState;
struct InputMgr;

// InputState::mHeldKeys, mPressedKeys, mReleasedKeys, mRepeatKeys
#define KEY_A 1
#define KEY_B 2
#define KEY_SELECT 4
#define KEY_START 8
#define KEY_RIGHT 0x10
#define KEY_LEFT 0x20
#define KEY_UP 0x40
#define KEY_DOWN 0x80
#define KEY_R 0x100
#define KEY_L 0x200
#define KEY_X 0x400
#define KEY_Y 0x800
#define KEY_TOUCH 0x4000
// updateMask of UpdateInputStates
#define INPUT_UPDATE_MAIN 2
#define INPUT_UPDATE_PLAYERS 4
#define INPUT_UPDATE_CAPTURE_LINE 8
#define INPUT_UPDATE_DIRECT 0x10
extern "C" s32 GetTime(void *time);
u32 ComputeRandomFromMacAndTime();
void SplitIntoFourDigitGroups(u32 value, u32 *low, u32 *high);
u32 GetLastFourMacBytes(u8 *mac);
void UpdateInputStates(InputMgr *input, u32 updateMask, u16 *firstInput, u16 *secondInput);
void UpdateDemoPen(InputMgr *input);
BOOL IsDemoPenFinished(InputMgr *input);
void StartDemoPen(InputMgr *input, s32 pathSet);
void SetDemoPenEnabled(InputMgr *input, BOOL enabled);
BOOL IsBit3KeyPressed(InputState *state);
void UpdateInputState(InputState *state, u16 *input);
void UpdateInputStateEmpty(InputState *state);
u16 GetRepeatKeys(InputState *state);
u32 GetReleasedKeys(InputState *state);

u16 GetHeldKeys(InputState *state);
u32 GetPressedKeys(InputState *state);
