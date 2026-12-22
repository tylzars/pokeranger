#include "code_020c7350.h"
#include "code_020c713c.h"
#include "code_020c6950.h"

void OS_SetArenaLo(OSArenaId id, void *newLo);
void OS_SetArenaHi(OSArenaId id, void *newHi);
void *GetInitArenaLo(u32 id);
void OS_SetProtectionRegion1(u32 a);
void OS_SetProtectionRegion2(u32 a);

u32 OSi_MainExArenaEnabled;
u32 OSi_Initialized;

void OS_InitArena(void) {
    if (OSi_Initialized != 0) {
        return;
    }
    OSi_Initialized = 1;
    OS_SetArenaHi(0, GetInitArenaHi(0));
    OS_SetArenaLo(0, GetInitArenaLo(0));
    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);
    OS_SetArenaHi(3, GetInitArenaHi(3));
    OS_SetArenaLo(3, GetInitArenaLo(3));
    OS_SetArenaHi(4, GetInitArenaHi(4));
    OS_SetArenaLo(4, GetInitArenaLo(4));
    OS_SetArenaHi(5, GetInitArenaHi(5));
    OS_SetArenaLo(5, GetInitArenaLo(5));
    OS_SetArenaHi(6, GetInitArenaHi(6));
    OS_SetArenaLo(6, GetInitArenaLo(6));
}

void OS_InitArenaEx(void) {
    OS_SetArenaHi(2, GetInitArenaHi(2));
    OS_SetArenaLo(2, GetInitArenaLo(2));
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
