#include "vram_lock_init_and_release.h"
#include "interrupt_and_copy_declarations.h"
#include "leading_zero_bit_count.h"

static u32 gVramLockedBanks;
static u16 OSi_vramLockId[9];

void OSi_InitVramExclusive(void) {
    s32 bankIndex;

    gVramLockedBanks = 0;
    for (bankIndex = 0; bankIndex < 9; bankIndex++) {
        OSi_vramLockId[bankIndex] = 0;
    }
}

void OSi_UnlockVram(u16 bank, u16 lockId) {
    u32 banks;
    u32 enabled;
    s32 i;
    enabled = OS_DisableInterrupts();
    banks = bank & gVramLockedBanks & 0x1ff;
    for (;;) {
        u32 keepMask;
        i = 31 - OsCountZeroBits(banks);
        if (i < 0) {
            break;
        }
        keepMask = ~(1 << i);
        banks &= keepMask;
        if (lockId == OSi_vramLockId[i]) {
            OSi_vramLockId[i] = 0;
            gVramLockedBanks &= keepMask;
        }
    }

    OS_RestoreInterrupts(enabled);
}
