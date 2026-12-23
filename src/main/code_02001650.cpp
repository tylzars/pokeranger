#include "main/code_02001650.h"
#include "main/code_02001af4.h"
#include "main/code_020aea9c.h"
#include "main/code_02001afc.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_02068fa4.h"
#include "code_020c8100.h"
#include "code_020c7d94.h"
#include "cpu_copy_fill_2.h"

InputMgr *gInputMgr;

#pragma thumb on

u32 GetReleasedKeys(Unk02001af4 *state) {
    return state->mReleasedKeys;
}

u16 GetRepeatKeys(Unk02001af4 *state) {
    return state->mRepeatKeys;
}

Unk02001af4::Unk02001af4() {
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

Unk02001af4::~Unk02001af4() {}

void UpdateInputStateEmpty(Unk02001af4 *state) {
    u16 empty[3];
    empty[0] = 0;
    empty[1] = 0;
    empty[2] = 0;
    UpdateInputState(state, empty);
}

void UpdateInputState(Unk02001af4 *state, u16 *input) {
    if (state->mDisabled == 0) {
        state->mTouchX = input[0];
        state->mTouchY = input[1];
        state->mTouchPos.mUnk_00 = state->mTouchX;
        state->mTouchPos.mUnk_04 = state->mTouchY;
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
        state->mTouchPos.mUnk_00 = state->mTouchPos.mUnk_04 = 0;
        state->mReleasedKeys = state->mRepeatKeys = 0;
        state->mPressedKeys = state->mReleasedKeys;
        state->mHeldKeys = state->mPressedKeys;
    }
}

BOOL IsBit3KeyPressed(Unk02001af4 *state) {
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
    mDemoPenBlock = (Unk020aef18C *) AllocBlock(4);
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

void SetDemoPenEnabled(InputMgr *input, s32 enabled) {
    u16 empty[3];
    input->mUseDemoPen = enabled;
    __clear(empty, 6);
    input->mDemoPenInput[0] = empty[0];
    input->mDemoPenInput[1] = empty[1];
    input->mDemoPenInput[2] = empty[2];
    if (enabled != 0) {
        if (input->mDemoPenPlayer == NULL) {
            Unk020aef18C *player = input->mDemoPenBlock;
            if (player != NULL) {
                player = ConstructDemoPenHandle(player);
            }
            input->mDemoPenPlayer = player;
        }
    } else {
        if (input->mDemoPenPlayer != NULL) {
            DestructDemoPenHandle(input->mDemoPenPlayer);
            input->mDemoPenPlayer = NULL;
        }
    }
}

void StartDemoPen(InputMgr *input, s32 pathSet) {
    if (input->mUseDemoPen != 0) {
        StartDemoPenHandle(input->mDemoPenPlayer, pathSet);
    }
}

BOOL IsDemoPenFinished(InputMgr *input) {
    if (input->mUseDemoPen != 0) {
        return IsDemoPenHandleFinished(input->mDemoPenPlayer);
    }
    return TRUE;
}

void UpdateDemoPen(InputMgr *input) {
    if (input->mUseDemoPen != 0) {
        if (input->mDemoPenPaused == 0) {
            UpdateDemoPenHandle(input->mDemoPenPlayer);
        }
    }
}

// Each mask bit picks input states to update; some take the demo pen input while it is on.
void UpdateInputStates(InputMgr *input, u32 updateMask, u16 *firstInput, u16 *secondInput) {
    if (updateMask & 1) {
        u16 filtered[3];
        __clear(filtered, 6);
        filtered[2] |= secondInput[2] & ~0x4000;
        if ((secondInput[2] & 0x4000) != 0) {
            filtered[0] = secondInput[0];
            filtered[1] = secondInput[1];
            filtered[2] |= 0x4000;
        }
        UpdateInputState(&input->mUnk_00, filtered);
    }
    if (updateMask & 0x10) {
        UpdateInputState(&input->mUnk_38, firstInput);
    }
    if (input->mUseDemoPen != 0) {
        if (updateMask & 4) {
            UpdateInputState(&input->mUnk_70[0], input->mDemoPenInput);
            UpdateInputState(&input->mUnk_8c[0], input->mDemoPenInput);
        }
        if (updateMask & 2) {
            UpdateInputState(&input->mUnk_1c, input->mDemoPenInput);
        }
        if (updateMask & 8) {
            UpdateInputState(&input->mUnk_54, input->mDemoPenInput);
        }
    } else {
        if (updateMask & 4) {
            UpdateInputState(&input->mUnk_70[0], secondInput);
            UpdateInputState(&input->mUnk_8c[0], secondInput);
        }
        if (updateMask & 2) {
            UpdateInputState(&input->mUnk_1c, firstInput);
        }
        if (updateMask & 8) {
            UpdateInputState(&input->mUnk_54, firstInput);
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

#pragma thumb off
