#include "Input/input_mgr_and_random_player_id.h"
#include "Input/input_key_getters.h"
#include "Input/demo_pen_script.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Math/random_next.h"
#include "Memory/new_and_block_alloc.h"
#include "Memory/new_and_delete.h"
#include "Runtime/memory_clear.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "Effect/polygon_effect_kind_updates.h"
#include "reset_request_and_mac_address.h"
#include "tick_counter_and_alarm_init.h"
#include "processor_copy_and_fill_loops.h"

u16 GetHeldKeys(InputState *state) {
    return state->mHeldKeys;
}

u32 GetPressedKeys(InputState *state) {
    return state->mPressedKeys;
}

InputMgr *gInputMgr;

u32 GetReleasedKeys(InputState *state) {
    return state->mReleasedKeys;
}

u16 GetRepeatKeys(InputState *state) {
    return state->mRepeatKeys;
}

InputState::InputState() {
    mDisabled = FALSE;
    mKeysDisabled = FALSE;
    mTouchX = 0;
    mTouchY = 0;
    mHeldKeys = 0;
    mPressedKeys = 0;
    mReleasedKeys = 0;
    mRepeatKeys = 0;
    mRepeatTimer = 0;
}

InputState::~InputState() {}

void UpdateInputStateEmpty(InputState *state) {
    u16 empty[3];
    empty[0] = 0;
    empty[1] = 0;
    empty[2] = 0;
    UpdateInputState(state, empty);
}

void UpdateInputState(InputState *state, u16 *input) {
    if (state->mDisabled == 0) {
        state->mTouchX = input[0];
        state->mTouchY = input[1];
        state->mTouchPos.mX = state->mTouchX;
        state->mTouchPos.mY = state->mTouchY;
        u16 keys = input[2];
        if (state->mKeysDisabled != 0) {
            keys = 0;
        }
        u16 changed = keys ^ state->mHeldKeys;
        state->mPressedKeys = keys & changed;
        state->mReleasedKeys = state->mHeldKeys & changed;
        if (state->mHeldKeys != keys) {
            state->mRepeatKeys = keys;
            state->mRepeatTimer = gInputMgr->mRepeatDelayFrameCount;
        } else {
            state->mRepeatTimer--;
            if (state->mRepeatTimer == 0) {
                state->mRepeatKeys = keys;
                state->mRepeatTimer = gInputMgr->mRepeatIntervalFrameCount;
            } else {
                state->mRepeatKeys = 0;
            }
        }
        state->mHeldKeys = keys;
    } else {
        state->mTouchX = state->mTouchY = 0;
        state->mTouchPos.mX = state->mTouchPos.mY = 0;
        state->mReleasedKeys = state->mRepeatKeys = 0;
        state->mPressedKeys = state->mReleasedKeys;
        state->mHeldKeys = state->mPressedKeys;
    }
}

BOOL IsBit3KeyPressed(InputState *state) {
    u32 hit = GetPressedKeys(state) & GetBit3KeyMask(state);
    if (hit != 0) {
        return TRUE;
    }
    return FALSE;
}

InputMgr::InputMgr() {
    mRepeatDelayFrameCount = 60;
    mRepeatIntervalFrameCount = 6;
    mUseDemoPen = FALSE;
    mDemoPenPaused = FALSE;
    mDemoPenPlayer = NULL;
    mDemoPenBlock = NULL;
    gInputMgr = this;
    mDemoPenInput[0] = 0;
    mDemoPenInput[1] = 0;
    mDemoPenInput[2] = 0;
    mDemoPenBlock = (DemoPenHandle *) AllocBlock(4);
}

InputMgr::~InputMgr() {
    gInputMgr = NULL;
    if (mUseDemoPen != 0) {
        SetDemoPenEnabled(this, FALSE);
    }
    if (mDemoPenBlock != NULL) {
        FreeBlock(mDemoPenBlock);
    }
}

void SetDemoPenEnabled(InputMgr *input, BOOL enabled) {
    u16 empty[3];
    input->mUseDemoPen = enabled;
    __clear(empty, 6);
    input->mDemoPenInput[0] = empty[0];
    input->mDemoPenInput[1] = empty[1];
    input->mDemoPenInput[2] = empty[2];
    if (enabled != 0) {
        if (input->mDemoPenPlayer == NULL) {
            input->mDemoPenPlayer = new (input->mDemoPenBlock) DemoPenHandle;
        }
    } else {
        if (input->mDemoPenPlayer != NULL) {
            input->mDemoPenPlayer->~DemoPenHandle();
            input->mDemoPenPlayer = NULL;
        }
    }
}

void StartDemoPen(InputMgr *input, s32 pathSet) {
    if (input->mUseDemoPen != 0) {
        input->mDemoPenPlayer->StartDemoPenHandle(pathSet);
    }
}

BOOL IsDemoPenFinished(InputMgr *input) {
    if (input->mUseDemoPen != 0) {
        return input->mDemoPenPlayer->IsDemoPenHandleFinished();
    }
    return TRUE;
}

void UpdateDemoPen(InputMgr *input) {
    if (input->mUseDemoPen != 0) {
        if (input->mDemoPenPaused == 0) {
            input->mDemoPenPlayer->UpdateDemoPenHandle();
        }
    }
}

// Each mask bit picks input states to update; some take the demo pen input while it is on.
void UpdateInputStates(InputMgr *input, u32 updateMask, u16 *firstInput, u16 *secondInput) {
    if (updateMask & 1) {
        u16 filtered[3];
        __clear(filtered, 6);
        filtered[2] |= secondInput[2] & ~KEY_TOUCH;
        if ((secondInput[2] & KEY_TOUCH) != 0) {
            filtered[0] = secondInput[0];
            filtered[1] = secondInput[1];
            filtered[2] |= KEY_TOUCH;
        }
        UpdateInputState(&input->mUnk_00, filtered);
    }
    if (updateMask & INPUT_UPDATE_DIRECT) {
        UpdateInputState(&input->mDirectInput, firstInput);
    }
    if (input->mUseDemoPen != 0) {
        if (updateMask & INPUT_UPDATE_PLAYERS) {
            UpdateInputState(&input->mPlayerTouchInputs[0], input->mDemoPenInput);
            UpdateInputState(&input->mPlayerPadInputs[0], input->mDemoPenInput);
        }
        if (updateMask & INPUT_UPDATE_MAIN) {
            UpdateInputState(&input->mInput, input->mDemoPenInput);
        }
        if (updateMask & INPUT_UPDATE_CAPTURE_LINE) {
            UpdateInputState(&input->mCaptureLineInput, input->mDemoPenInput);
        }
    } else {
        if (updateMask & INPUT_UPDATE_PLAYERS) {
            UpdateInputState(&input->mPlayerTouchInputs[0], secondInput);
            UpdateInputState(&input->mPlayerPadInputs[0], secondInput);
        }
        if (updateMask & INPUT_UPDATE_MAIN) {
            UpdateInputState(&input->mInput, firstInput);
        }
        if (updateMask & INPUT_UPDATE_CAPTURE_LINE) {
            UpdateInputState(&input->mCaptureLineInput, firstInput);
        }
    }
}

u32 GetLastFourMacBytes(u8 *mac) {
    u32 word = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        ((u8 *) &word)[i] = (mac + i)[2];
    }
    return word;
}

// Splits the low eight decimal digits into two four-digit groups.
void SplitIntoFourDigitGroups(u32 value, u32 *low, u32 *high) {
    *low = value % 10000;
    *high = value / 10000 % 10000;
}

// Random number seeded from the MAC address and the clock.
u32 ComputeRandomFromMacAndTime() {
    u32 macTail;
    u8 macAddress[6];
    u32 seed;
    RandomState random;
    u32 time[3];
    u32 steps;
    u32 i;
    OS_GetMacAddress(macAddress);
    macTail = GetLastFourMacBytes(macAddress);
    seed = *(u32 *) &macTail;
    if (GetTime(time) != 0) {
        MI_CpuFill8(time, 0, 12);
    }
    seed ^= ((time[2] & 0x3f) << 1) | (((time[0] & 0x1f) << 12) | ((time[1] & 0x3f) << 7));
    steps = (OS_GetTickLo() & 0x1f) + 2;
    random.mSeed = *(u32 *) &seed | 1;
    random.mValue = random.mSeed;
    for (i = 0; i < steps; i++) {
        NextRandom(&random);
    }
    random.mValue *= RANDOM_MULTIPLIER;
    u32 first = random.mValue;
    random.mValue = first * RANDOM_MULTIPLIER;
    return (first & 0xffff0000) | (random.mValue >> 16);
}
