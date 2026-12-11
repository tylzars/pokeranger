#include "model_texture_bind_2.h"

extern u32 data_020f6cd4;
extern u16 OSi_vramLockId[9];
u32 OS_DisableInterrupts(void);
s32 OsCountZeroBits(u32 a);
u32 OS_RestoreInterrupts(u32 a);

void OSi_InitVramExclusive(void) {
    s32 bankIndex;

    data_020f6cd4 = 0;
    for (bankIndex = 0; bankIndex < 9; bankIndex++) {
        OSi_vramLockId[bankIndex] = 0;
    }
}

void OSi_UnlockVram(u16 bank, u16 lockId) {
    u32 m;
    u32 s;
    s32 i;
    s = OS_DisableInterrupts();
    m = bank & data_020f6cd4 & 0x1ff;
    for (;;) {
        u32 t;
        i = 31 - OsCountZeroBits(m);
        if (i < 0) {
            break;
        }
        t = ~(1 << i);
        m &= t;
        if (lockId == OSi_vramLockId[i]) {
            OSi_vramLockId[i] = 0;
            data_020f6cd4 &= t;
        }
    }

    OS_RestoreInterrupts(s);
}
