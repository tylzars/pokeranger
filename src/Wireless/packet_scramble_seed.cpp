#include "Wireless/packet_scramble_seed.h"
#include "tick_counter_and_alarm_init.h"
#include "registers.h"

u32 MakeScrambleSeed() {
    u16 lineCount = reg_GX_VCOUNT;
    u32 tick = OS_GetTick();
    return ((tick + lineCount) & ~1) + 1;
}
