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

UnkStruct_020f1878 *data_020f1878;

#pragma thumb on

u32 func_02001af0(Unk02001af4 *state) {
    return state->mUnk_0a;
}

u16 func_02001aec(Unk02001af4 *state) {
    return state->mUnk_0c;
}

Unk02001af4::Unk02001af4() {
    mUnk_00 = 0;
    mUnk_01 = 0;
    mUnk_02 = 0;
    mUnk_04 = 0;
    mUnk_06 = 0;
    mUnk_08 = 0;
    mUnk_0a = 0;
    mUnk_0c = 0;
    mUnk_10 = 0;
}

Unk02001af4::~Unk02001af4() {}

void func_02001ab8(Unk02001af4 *state) {
    u16 empty[3];
    empty[0] = 0;
    empty[1] = 0;
    empty[2] = 0;
    UpdateInputState(state, empty);
}

void UpdateInputState(Unk02001af4 *state, u16 *input) {
    if (state->mUnk_00 == 0) {
        state->mUnk_02 = input[0];
        state->mUnk_04 = input[1];
        state->mUnk_14.mUnk_00 = state->mUnk_02;
        state->mUnk_14.mUnk_04 = state->mUnk_04;
        u16 keys = input[2];
        if (state->mUnk_01 != 0) {
            keys = 0;
        }
        u16 changed = keys ^ state->mUnk_06;
        state->mUnk_08 = keys & changed;
        state->mUnk_0a = state->mUnk_06 & changed;
        if (state->mUnk_06 != keys) {
            state->mUnk_0c = keys;
            state->mUnk_10 = data_020f1878->mUnk_a8;
        } else {
            state->mUnk_10--;
            if (state->mUnk_10 == 0) {
                state->mUnk_0c = keys;
                state->mUnk_10 = data_020f1878->mUnk_ac;
            } else {
                state->mUnk_0c = 0;
            }
        }
        state->mUnk_06 = keys;
    } else {
        state->mUnk_02 = state->mUnk_04 = 0;
        state->mUnk_14.mUnk_00 = state->mUnk_14.mUnk_04 = 0;
        state->mUnk_0a = state->mUnk_0c = 0;
        state->mUnk_08 = state->mUnk_0a;
        state->mUnk_06 = state->mUnk_08;
    }
}

int func_02001a04(Unk02001af4 *state) {
    u32 hit = func_02001af4(state) & GetBit3KeyMask(state);
    if (hit != 0) {
        return TRUE;
    }
    return FALSE;
}

UnkStruct_020f1878::UnkStruct_020f1878() {
    mUnk_a8 = 60;
    mUnk_ac = 6;
    mUnk_b0 = FALSE;
    mUnk_b1 = FALSE;
    mUnk_b8 = NULL;
    mUnk_bc = NULL;
    data_020f1878 = this;
    mUnk_b2[0] = 0;
    mUnk_b2[1] = 0;
    mUnk_b2[2] = 0;
    mUnk_bc = (Unk020aef18C *) func_020b20e8(4);
}

UnkStruct_020f1878::~UnkStruct_020f1878() {
    data_020f1878 = NULL;
    if (mUnk_b0 != 0) {
        func_0200188c(this, FALSE);
    }
    if (mUnk_bc != NULL) {
        func_020b20b0(mUnk_bc);
    }
}

void func_0200188c(UnkStruct_020f1878 *input, s32 enabled) {
    u16 empty[3];
    input->mUnk_b0 = enabled;
    __clear(empty, 6);
    input->mUnk_b2[0] = empty[0];
    input->mUnk_b2[1] = empty[1];
    input->mUnk_b2[2] = empty[2];
    if (enabled != 0) {
        if (input->mUnk_b8 == NULL) {
            Unk020aef18C *player = input->mUnk_bc;
            if (player != NULL) {
                player = func_020aed98(player);
            }
            input->mUnk_b8 = player;
        }
    } else {
        if (input->mUnk_b8 != NULL) {
            func_020aed28(input->mUnk_b8);
            input->mUnk_b8 = NULL;
        }
    }
}

void func_02001870(UnkStruct_020f1878 *input, s32 pathSet) {
    if (input->mUnk_b0 != 0) {
        func_020aecb4(input->mUnk_b8, pathSet);
    }
}

s32 func_02001850(UnkStruct_020f1878 *input) {
    if (input->mUnk_b0 != 0) {
        return func_020aec90(input->mUnk_b8);
    }
    return TRUE;
}

void UpdateDemoPen(UnkStruct_020f1878 *input) {
    if (input->mUnk_b0 != 0) {
        if (input->mUnk_b1 == 0) {
            func_020aecc0(input->mUnk_b8);
        }
    }
}

// Each mask bit picks input states to update; some take the demo pen input while it is on.
void UpdateInputStates(UnkStruct_020f1878 *input, u32 updateMask, u16 *firstInput, u16 *secondInput) {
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
    if (input->mUnk_b0 != 0) {
        if (updateMask & 4) {
            UpdateInputState(&input->mUnk_70[0], input->mUnk_b2);
            UpdateInputState(&input->mUnk_8c[0], input->mUnk_b2);
        }
        if (updateMask & 2) {
            UpdateInputState(&input->mUnk_1c, input->mUnk_b2);
        }
        if (updateMask & 8) {
            UpdateInputState(&input->mUnk_54, input->mUnk_b2);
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
void func_020016e0(u32 value, u32 *low, u32 *high) {
    *low = value % 10000;
    *high = value / 10000 % 10000;
}

// Random number seeded from the MAC address and the clock.
u32 ComputeRandomFromMacAndTime() {
    u32 macTail;
    u8 macAddress[6];
    u32 seed;
    Unk020b2bfc random;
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
    random.mUnk_00 = *(u32 *) &seed | 1;
    random.mUnk_04 = random.mUnk_00;
    for (i = 0; i < steps; i++) {
        func_020b2bfc(&random);
    }
    random.mUnk_04 *= 0x5d588b65;
    u32 first = random.mUnk_04;
    random.mUnk_04 = first * 0x5d588b65;
    return (first & 0xffff0000) | (random.mUnk_04 >> 16);
}

#pragma thumb off
