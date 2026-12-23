#pragma once

#include "types.h"
#include "lock_id_and_cartridge_unlock.h"
#include "Memory/initialize_class_and_arena_heap.h"
#include "console_type_detection.h"
#include "real_time_clock_requests.h"

#pragma push
#pragma thumb off

struct FontHolder;

extern FontHolder *gFontHolder;

struct InitializeParams;
struct CallQueue;
class TextureVramMgr;
class FileSystem;
class Microphone;

extern CallQueue *gCallQueue;

void ClearVideoMemory();
void InitHardware();
void *AllocGlobalHeapBlock(s32 size, s32 heapIndex, ...);

inline void *operator new(unsigned long size, s32 heapIndex) {
    return AllocGlobalHeapBlock(size, heapIndex);
}
void FreeArenaHeapBlock(ArenaHeap *arenaHeaps, s32 heapIndex, void *block, ...);
void *AllocArenaHeapBlock(ArenaHeap *arenaHeaps, s32 heapIndex, s32 size, ...);
u32 *AllocMainArenaRegion(ArenaHeap *arenaHeaps, u32 size, ...);
u32 *AllocArenaRegion(ArenaHeap *arenaHeaps, u32 size, OSArenaId arenaId, ...);
s32 CreateArenaHeap(ArenaHeap *arenaHeaps, OSArenaId arenaId, u32 size, ...);
void InitArenaHeaps(ArenaHeap *arenaHeaps, u32 extraHeapCount, ...);
void InitArenaHeap(ArenaHeap *arenaHeaps, ArenaHeap *arenaHeap, OSArenaId arenaId, u32 size, ...);
void ReadArenaBounds(ArenaHeap *arenaHeaps);

namespace HSN {

class ControllerStd;

class InitializeStd : public Initialize {
public:
    InitializeStd();
    InitializeStd(InitializeParams *params);
    virtual ~InitializeStd();
    virtual void CreateTextureVramMgr();
    void CreateSystemObjects();

    /* 38 */ TextureVramMgr *mTextureVramMgr;
    /* 3c */ ControllerStd *mController;
    /* 40 */ FileSystem *mFileSystem;
    /* 44 */ CallQueue *mCallQueue;
    /* 48 */ u8 pad_48[0x4];
    /* 4c */ Microphone *mMicrophone;
};

} // namespace HSN

#pragma pop
