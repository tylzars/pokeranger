#pragma once

#include "types.h"
#include "lock_id_and_cartridge_unlock.h"
#include "Save/save_store.h"
#include "Runtime/hsn_templates.h"
#include "Camera/camera.h"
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
struct ArenaHeap {
    /* 00 */ void *mBlock;
    /* 04 */ s32 mHeap;
    /* 08 */ OSArenaId mArenaId;
};

namespace HSN {
class Initialize;
}
extern HSN::Initialize *gInitialize;
// Points at the Initialize object's mUnusedVBlankWord while that object lives; nothing reads it.
extern s32 *gUnusedVBlankWord;
extern ArenaHeap *gArenaHeaps;

namespace HSN {

template <> class Singleton<Initialize> {
public:
    Singleton() {
        gInitialize = (Initialize *) this;
    }
    ~Singleton() {
        gInitialize = NULL;
    }
};

class Initialize : public Singleton<Initialize> {
public:
    Initialize();
    Initialize(InitializeParams *params);
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    virtual ~Initialize() {
        gUnusedVBlankWord = NULL;
        ClearExceptionHandlerPointer(&mExceptionHandler);
        gArenaHeaps = NULL;
    }
    virtual void CreateTextureVramMgr() {}
    void InitDevices();

    /* 04 */ ArenaHeap mArenaHeaps[2];
    /* 1c */ s32 mExceptionHandler;
    /* 20 */ s32 mUnusedVBlankWord;
    /* 24 */ CardBackup mCardBackup;
    /* 34 */ s32 mLockId;
};

} // namespace HSN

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
