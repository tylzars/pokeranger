#pragma once

#include "types.h"
#include "Save/save_store.h"
#include "Character/character_mgr.h"
#include "Runtime/hsn_templates.h"
#include "Camera/camera.h"
#include "console_type_detection.h"

#pragma push
#pragma thumb off

struct InitializeParams;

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

#pragma pop
