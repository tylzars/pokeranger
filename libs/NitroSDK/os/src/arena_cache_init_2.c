#include "arena_cache_init_2.h"

void *OS_GetArenaLo(OSArenaId id);
void *OS_GetArenaHi(OSArenaId id);

void OS_SetArenaHi(OSArenaId id, void *newHi) {
    SYSTEM_WORK_PTR->mArenaInfo.hi[id] = newHi;
}

// Stores the Lo bound of the arena.
void OS_SetArenaLo(OSArenaId id, void *newLo) {
    SYSTEM_WORK_PTR->mArenaInfo.lo[id] = newLo;
}

void *OS_AllocFromArenaLo(OSArenaId id, u32 size, u32 align) {
    u32 d = (u32) OS_GetArenaLo(id);
    u32 e;
    u32 f;

    if (d == 0) {
        return 0;
    }
    e = ~(align - 1) & (d + align - 1);
    f = e + size;
    f = ~(align - 1) & (f + align - 1);
    if (f > (u32) OS_GetArenaHi(id)) {
        return 0;
    }
    OS_SetArenaLo(id, (void *) f);
    return (void *) e;
}
