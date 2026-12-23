#include "memory_arena_bounds_and_init.h"
#include "console_type_detection.h"
#include "interrupt_callbacks_and_enable_mask.h"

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

extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];

void *GetInitArenaHi(s32 arenaId) {
    switch (arenaId) {
        case 0:
            return (void *) 0x023e0000;
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return 0;
            }
            return (void *) 0x2700000;
        case 3:
            return (void *) 0x2000000;
        case 4: {
            u32 stackTop = (u32) DTCM_STACKS_END - (u32) SDK_IRQ_STACKSIZE;
            s32 stackSize = (s32) SDK_SYS_STACKSIZE;

            if (stackSize == 0) {
                u32 address = (u32) &OSi_IrqThreadQueue;

                if (address < 0x027c0060) {
                    address = 0x027c0060;
                }
                return (void *) address;
            }
            if (stackSize < 0) {
                return (void *) ((u32) &OSi_IrqThreadQueue - stackSize);
            }
            return (void *) (stackTop - stackSize);
        }
        case 5:
            return (void *) 0x027ff680;
        case 6:
            return (void *) 0x037f8000;
    }
    return 0;
}

void *GetInitArenaLo(u32 arenaId) {
    switch (arenaId) {
        case 0:
            return (void *) 0x0210cac0;
        case 2:
            if (OSi_MainExArenaEnabled == 0 || (OS_GetConsoleType() & 3) == 1) {
                return 0;
            }
            return (void *) 0x2400000;
        case 3:
            return (void *) 0x01fff760;
        case 4:
            return (void *) 0x027c0060;
        case 5:
            return (void *) 0x027ff000;
        case 6:
            return (void *) 0x037f8000;
    }
    return 0;
}

void OS_SetArenaHi(OSArenaId id, void *newHi) {
    SYSTEM_WORK_PTR->mArenaInfo.hi[id] = newHi;
}

// Stores the Lo bound of the arena.
void OS_SetArenaLo(OSArenaId id, void *newLo) {
    SYSTEM_WORK_PTR->mArenaInfo.lo[id] = newLo;
}

void *OS_AllocFromArenaLo(OSArenaId id, u32 size, u32 align) {
    u32 arenaLo = (u32) OS_GetArenaLo(id);
    u32 block;
    u32 newArenaLo;

    if (arenaLo == 0) {
        return 0;
    }
    block = ~(align - 1) & (arenaLo + align - 1);
    newArenaLo = block + size;
    newArenaLo = ~(align - 1) & (newArenaLo + align - 1);
    if (newArenaLo > (u32) OS_GetArenaHi(id)) {
        return 0;
    }
    OS_SetArenaLo(id, (void *) newArenaLo);
    return (void *) block;
}
