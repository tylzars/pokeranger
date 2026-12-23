#include "Input/input_mgr_and_random_player_id.h"
#include "Input/demo_pen_script.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Math/random.h"
#include "Memory/new_and_delete.h"
#include "Runtime/memory_clear.h"
#include "Runtime/array_runtime.h"
#include "Effect/polygon_effect.h"
#include "reset_request_and_mac_address.h"
#include "tick_counter_and_alarm_init.h"
#include "processor_copy_and_fill_loops.h"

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
