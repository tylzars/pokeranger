#include "code_020c7350.h"

void OS_SetArenaLo(OSArenaId id, void *newLo);
void OS_SetArenaHi(OSArenaId id, void *newHi);
void *func_020c713c(u32 id);
void *func_020c7224(s32 id);
extern u32 OSi_Initialized;
void OS_SetProtectionRegion1(u32 a);
extern u32 OSi_MainExArenaEnabled;
u32 OS_GetConsoleType(void);
void OS_SetProtectionRegion2(u32 a);

void OS_InitArena(void) {
    if (OSi_Initialized != 0) {
        return;
    }
    OSi_Initialized = 1;
    OS_SetArenaHi(0, func_020c7224(0));
    OS_SetArenaLo(0, func_020c713c(0));
    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);
    OS_SetArenaHi(3, func_020c7224(3));
    OS_SetArenaLo(3, func_020c713c(3));
    OS_SetArenaHi(4, func_020c7224(4));
    OS_SetArenaLo(4, func_020c713c(4));
    OS_SetArenaHi(5, func_020c7224(5));
    OS_SetArenaLo(5, func_020c713c(5));
    OS_SetArenaHi(6, func_020c7224(6));
    OS_SetArenaLo(6, func_020c713c(6));
}

void OS_InitArenaEx(void) {
    OS_SetArenaHi(2, func_020c7224(2));
    OS_SetArenaLo(2, func_020c713c(2));
    if (OSi_MainExArenaEnabled != 0 && (OS_GetConsoleType() & 3) != 1) {
        return;
    }
    OS_SetProtectionRegion1(0x0200002b);
    OS_SetProtectionRegion2(0x023e0021);
}

void *OS_GetArenaHi(OSArenaId id) {
    return SYSTEM_WORK_PTR->mArenaInfo.hi[id];
}

// Returns the Lo bound of the arena.
void *OS_GetArenaLo(OSArenaId id) {
    return SYSTEM_WORK_PTR->mArenaInfo.lo[id];
}
