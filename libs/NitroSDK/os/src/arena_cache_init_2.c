#include "arena_cache_init_2.h"
#include "code_020c7350.h"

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
