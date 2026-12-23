#include "File/file_system_and_microphone.h"
#include "rom_archive_init_and_callbacks.h"
#include "microphone_sampling_requests.h"
#include "tick_counter_and_alarm_init.h"
#include "power_management_commands.h"
#include "Mode/game_main_loop.h"
#include "Memory/startup_memory_and_devices.h"

#pragma optimization_level 0
#pragma thumb on

FileSystem *gFileSystem;
u32 gCompressionHeader;

u32 FileSystemAllocFromIndexedHeap(u32 size, u32 heapIndex) {
    return (u32) AllocArenaHeapBlock(gArenaHeaps, heapIndex, size);
}

FileSystem::FileSystem(u32 dmaNo, ...) {
    mBuffer = 0;
    gFileSystem = this;
    if (IsAvailable() == 0) {
        FS_Init(dmaNo);
    }
}

BOOL LoadFileSystemTable(FileSystem *table) {
    u32 size;
    size = FS_TryLoadTable(0, 0);
    table->mBuffer = FileSystemAllocFromIndexedHeap((size / 4) << 2, 0);
    if (FS_TryLoadTable(table->mBuffer, size) <= size) {
        return TRUE;
    }
    return FALSE;
}
